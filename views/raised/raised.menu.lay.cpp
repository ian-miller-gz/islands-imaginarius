// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <format>

#include "raised.menu.internal.hpp"

namespace {
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::MENU;

constexpr Float LEAST = 176.0f, EDGE = 12.0f, MORE = 16.0f;
constexpr Float SIZE = 14.0f, SMALL = 13.0f, DOWN = 5.0f, DEEP = 16.0f;
constexpr Float TICK = 20.0f, APART = 24.0f, RIM = 1.0f;

auto ticked(const Vector<Line> &lines) -> Float {
  return std::ranges::any_of(lines, &Line::ticked) ? ::TICK : 0.0f;
}

auto needed(const Line &line) -> Float {
  const Float key = ROOM::wide(line.key, ::SMALL);
  const Float more = *line.leads == '\0' ? 0.0f : ::MORE;
  const Float east = key > 0.0f ? key : more;
  return ROOM::wide(line.text, ::SIZE) + (east > 0.0f ? ::APART + east : 0.0f);
}

auto inked(GUI::Handle page, const Line &line, STRING::Hot style = "ink")
  -> GFX::Color {
  return line.able ? GUI::GET::style(page, style).color
                   : GUI::GET::style(page, "idle").edge;
}

auto dressed(const Line &line, Flag lit) -> STRING::Hot {
  return !line.able ? "idle" : lit ? "mark" : "entry";
}

void named(GUI::Handle page, const String &row, const Line &line, Float from) {
  const String name = row + ".name";
  GUI::set(page, name.c_str(), GUI::Position{::EDGE - ::RIM + from, ::DOWN});
  GUI::set(page, name.c_str(), GUI::Text{line.text});
  GUI::set(page, name.c_str(), ::inked(page, line));
}

void marked(GUI::Handle page, const String &row, const Line &line) {
  const String tick = row + ".tick", rule = row + ".rule", more = row + ".more";
  const Flag leads = *line.leads != '\0';
  GUI::set(page, tick.c_str(), GUI::Visibility{line.ticked});
  GUI::set(page, rule.c_str(), GUI::Visibility{line.begins});
  GUI::set(page, more.c_str(), GUI::Visibility{leads});
  if (leads) GUI::set(page, more.c_str(), ::inked(page, line));
}

void written(
  GUI::Handle page, const String &row, const Line &line, Float from) {
  const String key = row + ".key";
  ::named(page, row, line, from);
  GUI::set(
    page, key.c_str(),
    GUI::Extent{std::ceil(ROOM::wide(line.key, ::SMALL)), ::DEEP});
  GUI::set(page, key.c_str(), GUI::Text{line.key});
  GUI::set(page, key.c_str(), ::inked(page, line, "muted"));
  ::marked(page, row, line);
}

}  // namespace

auto PHOTO::VIEWS::MENU::size(const Vector<Line> &lines) -> GUI::Extent {
  Float most = 0.0f;
  for (const Line &line : lines) most = std::max(most, ::needed(line));
  return {
    std::max(::LEAST, std::ceil(most + ::ticked(lines) + 2 * ::EDGE)),
    Float(lines.size()) * PITCH + 2 * AIR};
}

void PHOTO::VIEWS::MENU::lay(Level level) {
  const Standing &now = state(level);
  const auto [x, y, wide, deep] = now.hung.box;
  const GUI::Handle page = FACE::GET::page(PAGES[level]);
  const STRING::Hot list = ROWS[level];
  GUI::set(page, list, GUI::Extent{wide - 2 * ::RIM, deep - 2 * AIR + ::RIM});
  GUI::set(page, list, GUI::Rows{now.lines.size()});
  const Whole first = GUI::GET::first(page, list);
  const Whole shown = GUI::GET::window(page, list);
  const Float from = ::ticked(now.lines);
  for (Whole row = 0; row < shown && first + row < now.lines.size(); ++row) {
    const Line &line = now.lines[first + row];
    const String id = std::format("{}.{}", list, row);
    const Flag lit = now.lit && now.cursor == first + row;
    GUI::set(page, id.c_str(), GUI::Style{::dressed(line, lit)});
    ::written(page, id, line, from);
  }
}

auto PHOTO::VIEWS::MENU::pressed(Level level) -> Whole {
  const GUI::Handle page = FACE::GET::page(PAGES[level]);
  return GUI::GET::activated(page, ROWS[level])
           ? GUI::GET::cursor(page, ROWS[level])
           : NONE;
}
