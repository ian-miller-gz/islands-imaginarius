// SPDX-License-Identifier: AGPL-3.0-or-later
#include "keys.hpp"

#include <algorithm>
#include <ranges>
#include <string_view>

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PHOTO::KEYS::Row;
using std::views::chunk_by;

constexpr STRING::Hot LIST = "keys.rows";
constexpr Whole REST = 1;
Whole top = 0;

auto lines() -> Vector<Vector<Row>> {
  Vector<Vector<Row>> made;
  for (auto rows : HEARING::GET::listed() | chunk_by(PHOTO::KEYS::alike))
    made.emplace_back(rows.begin(), rows.end());
  return made;
}

auto room(GUI::Handle page) -> Whole {
  return Whole(
    GUI::GET::extent(page, ::LIST).h / GUI::GET::pitch(page, ::LIST));
}

auto pressed(GUI::Handle page) -> Flag {
  return std::ranges::any_of(GUI::GET::events(page), [](const auto &event) {
    return event.kind == GUI::Event::CLICKED &&
           String(event.id).starts_with(::LIST);
  });
}

void scrolled(GUI::Handle page, Whole count) {
  const Whole deep = ::room(page), last = count > deep ? count - deep : 0;
  const Whole cursor = GUI::GET::cursor(page, ::LIST), rest = ::top + ::REST;
  if (cursor == rest)
    ::top = std::min(GUI::GET::first(page, ::LIST), last);
  else if (!::pressed(page))
    ::top = std::min(::top + cursor - std::min(rest, ::top + cursor), last);
  GUI::set(page, ::LIST, GUI::Cursor{::top + ::REST});
  GUI::set(page, ::LIST, GUI::Scroll{::top});
}

auto area(const Vector<Row> &keys) {
  return std::string_view(keys.front().area);
}

void written(
  GUI::Handle page, Whole place, const Vector<Row> &keys, Flag headed) {
  const Row &row = keys.front();
  const Flag idle = VIEWS::KEYS::silenced() && PHOTO::KEYS::plain(row.chord);
  struct Said {
    STRING::Hot cell = "";
    String text;
    STRING::Hot style = "muted";
  };
  const String area =
    headed ? PHOTO::TEXT::get(PHOTO::KEYS::id({.area = row.area})) : String();
  const Said said[] = {
    {".area", area},
    {".act", PHOTO::TEXT::get(PHOTO::KEYS::id(row)), "ink"},
    {".keys", HEARING::spelled(row.area, row.act)}};
  for (const auto &[cell, text, style] : said) {
    const String id = String(::LIST) + "." + std::to_string(place) + cell;
    GUI::set(page, id.c_str(), GUI::Text{text});
    GUI::set(
      page, id.c_str(),
      idle ? GUI::GET::style(page, "idle").edge
           : GUI::GET::style(page, style).color);
  }
}

}  // namespace

void PHOTO::VIEWS::KEYS::stand(GUI::Handle page) {
  GUI::set(page, ::LIST, GUI::Rows{::lines().size()});
  GUI::set(page, ::LIST, GUI::Cursor{::top + ::REST});
  GUI::set(page, ::LIST, GUI::Scroll{::top});
}

void PHOTO::VIEWS::KEYS::list(GUI::Handle page) {
  const Vector<Vector<Row>> lines = ::lines();
  ::scrolled(page, lines.size());
  const Whole shown = std::min(::room(page), lines.size() - ::top);
  for (Whole place = 0, at = ::top; place < shown; ++place, ++at) {
    const Flag headed =
      place == 0 || ::area(lines[at]) != ::area(lines[at - 1]);
    ::written(page, place, lines[at], headed);
  }
}
