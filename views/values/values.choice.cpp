// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <string_view>

#include "../../composite.hpp"
#include "../../text.hpp"
#include "values.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using VALUES::Row;

constexpr STRING::Hot CHOSEN = "selected", REST = "word", VALUE = ".value";
constexpr Float SIZE = 14.0f, AROUND = 28.0f;

auto said(const Row &row, Whole word) -> String {
  return SHEET::word(row.sheet, VALUES::field(row), word, [](const String &id) {
    return PHOTO::TEXT::get(id);
  });
}

auto group(std::string_view word) -> Whole {
  for (const COMPOSITE::Mode &mode : COMPOSITE::modes())
    if (word == mode.name) return mode.group;
  return 0;
}

void raised(const Row &row, Whole now) {
  const Vector<STRING::Hot> &words = VALUES::field(row).words;
  Vector<MENU::Item> items;
  for (Whole one = 0; one < words.size(); ++one)
    items.push_back(
      {.text = ::said(row, one),
       .ticked = one == now,
       .begins = one > 0 && ::group(words[one]) != ::group(words[one - 1])});
  MENU::raise(row.id, items, {row.page, row.id});
}

auto listed(const Row &row, Whole now) -> Whole {
  if (VALUES::pressed(row, row.id) && !VALUES::idle(row)) ::raised(row, now);
  const Whole taken = MENU::taken(row.id);
  if (taken < VALUES::field(row).words.size()) now = taken;
  const Float room = GUI::GET::extent(row.document, row.id).w - ::AROUND;
  GUI::set(
    row.document, (String(row.id) + ::VALUE).c_str(),
    GUI::Text{ROOM::cut(::said(row, now), ::SIZE, room)});
  return now;
}

auto celled(const Row &row) -> Flag {
  const SHEET::Field &field = VALUES::field(row);
  if (field.kind == SHEET::MARKS || field.words.size() < SHEET::BRIEF)
    return false;
  const String cell = String(row.id) + ::VALUE;
  return field.words.size() >= SHEET::LISTED ||
         GUI::GET::extent(row.document, cell.c_str()).w > 0.0f;
}

auto worded(const Row &row, Whole now) -> Whole {
  const SHEET::Field &field = VALUES::field(row);
  if (::celled(row)) return ::listed(row, now);
  const auto id = [&row](STRING::Hot word) {
    return String(row.id) + "." + word;
  };
  for (Whole one = 0; one < field.words.size(); ++one)
    if (VALUES::pressed(row, id(field.words[one]))) now = one;
  for (Whole one = 0; one < field.words.size(); ++one)
    GUI::set(
      row.document, id(field.words[one]).c_str(),
      GUI::Style{one == now ? ::CHOSEN : ::REST});
  return now;
}

}  // namespace

auto PHOTO::VIEWS::VALUES::chosen(const Row &row) -> Told {
  Float &now = value(row);
  const Whole before = Whole(std::llround(now)), then = ::worded(row, before);
  now = Float(then);
  return then == before ? STILL : SET;
}

auto PHOTO::VIEWS::VALUES::paged(const Row &row) -> Told {
  dimmed(row);
  row.standing.page = ::worded(row, idle(row) ? 0 : row.standing.page);
  return STILL;
}
