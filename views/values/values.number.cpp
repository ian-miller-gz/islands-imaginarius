// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <optional>
#include <utility>

#include "values.hpp"
#include "values.written.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using VALUES::Row;
using VALUES::Told;

String sliding;

auto barred(const Row &row) -> String {
  const String id = String(row.id) + ".bar";
  return GUI::GET::dial(row.document, id.c_str()).most > 0.0f ? id : String();
}

auto slid(const Row &row, const String &bar, Float now)
  -> std::optional<Float> {
  if (bar.empty() || !GUI::GET::dialled(row.document, bar.c_str())) return {};
  const SHEET::Field &field = VALUES::field(row);
  const Float at = GUI::GET::value(row.document, bar.c_str());
  const Float then = SHEET::valued(field, at);
  const Flag held = GUI::GET::held(row.document);
  const Flag released = std::exchange(::sliding, held ? bar : String()) == bar;
  if (then != now || held || released) return then;
  return SHEET::stepped(field, now, at > SHEET::along(field, now) ? 1 : -1);
}

auto walked(const Row &row) -> Flag {
  const VALUES::Typing &typing = VALUES::typing();
  return typing.id == row.id && typing.page == row.page && typing.turns != 0;
}

auto turned(const Row &row, Float now) -> std::optional<Float> {
  VALUES::Typing &typing = VALUES::typing();
  if (::walked(row))
    return SHEET::stepped(
      VALUES::field(row), now, std::exchange(typing.turns, 0));
  if (!GUI::GET::dialled(row.document, row.id)) return {};
  if (VALUES::pull().stands && VALUES::pull().pulled) return {};
  const Float turns = GUI::GET::value(row.document, row.id);
  if (turns > VALUES::FAR) return VALUES::resting(row);
  return SHEET::stepped(VALUES::field(row), now, Integer(std::lround(turns)));
}

auto typed(const Row &row) -> std::optional<Float> {
  const VALUES::Typing &typing = VALUES::typing();
  const Flag stood = typing.id == row.id && typing.page == row.page;
  const Flag left = stood && GUI::GET::editing(row.document) != row.id;
  if (!left && !GUI::GET::committed(row.document, row.id)) return {};
  const String text = String(GUI::GET::text(row.document, row.id));
  if (stood && text == typing.text) return {};
  return SHEET::read(VALUES::field(row), text);
}

}  // namespace

auto PHOTO::VIEWS::VALUES::numbered(const Row &row) -> Told {
  const String bar = ::barred(row);
  Float &now = value(row);
  const Float before = now;
  now = ::typed(row).value_or(now);
  const Flag opens = ::walked(row);
  now = ::turned(row, now).value_or(now);
  now = pulled(row, now).value_or(now);
  now = ::slid(row, bar, now).value_or(now);
  VALUES::wrote(row, bar, opens);
  if (now == before) return STILL;
  return GUI::GET::held(row.document) ? PULLED : SET;
}
