// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <array>

#include "raised.menu.internal.hpp"
#include "../views.marked.hpp"

namespace {
using namespace PHOTO::VIEWS::MENU;

auto able(const Line &line) -> Flag { return line.able; }

}  // namespace

auto PHOTO::VIEWS::MENU::state(Level level) -> Standing & {
  static std::array<Standing, LEVELS> now;
  return now[level];
}

auto PHOTO::VIEWS::MENU::stands(Level level) -> Flag {
  return *state(level).name != '\0';
}

auto PHOTO::VIEWS::MENU::box(Level level) -> ROOM::Box {
  return state(level).hung.box;
}

auto PHOTO::VIEWS::MENU::GET::marked() -> Whole {
  const Standing &now = state(FIRST);
  return stands(FIRST) && now.lit ? now.cursor : NONE;
}

void PHOTO::VIEWS::MENU::clear(Level level) {
  Standing &now = state(level);
  now.name = "";
  now.hung.box = {};
  now.lines.clear();
  now.row = NONE;
}

void PHOTO::VIEWS::MENU::fill(
  Level level, STRING::Hot name, Vector<Line> lines, Flag filed) {
  Standing &now = state(level);
  now.name = name;
  now.lines = std::move(lines);
  now.filed = filed;
  now.lit = false;
  GUI::set(FACE::GET::page(PAGES[level]), ROWS[level], GUI::Scroll{0});
  GUI::set(FACE::GET::page(PAGES[level]), ROWS[level], GUI::Cursor{0});
  now.cursor = 0;
}

void PHOTO::VIEWS::MENU::mark(Level level, Whole row) {
  Standing &now = state(level);
  now.lit = row < now.lines.size();
  if (!now.lit || now.cursor == row) return;
  now.cursor = row;
  GUI::set(FACE::GET::page(PAGES[level]), ROWS[level], GUI::Cursor{row});
}

void PHOTO::VIEWS::MENU::point(Whole row) {
  if (!stands(FIRST)) return;
  mark(FIRST, row);
  lay(FIRST);
}

void PHOTO::VIEWS::MENU::light() {
  const Level level = stands(SECOND) ? SECOND : FIRST;
  const Vector<Line> &lines = state(level).lines;
  const auto first = std::ranges::find_if(lines, ::able);
  if (first != lines.end()) mark(level, Whole(first - lines.begin()));
  settle(level);
}

void PHOTO::VIEWS::MENU::follow(Level level) {
  Standing &now = state(level);
  const Whole count = now.lines.size();
  const Whole at = GUI::GET::cursor(FACE::GET::page(PAGES[level]), ROWS[level]);
  if (count == 0 || at == now.cursor || at >= count) return;
  const Flag wraps = now.cursor + 1 == count && at == 0;
  const Flag back = at + 1 == count && now.cursor == 0;
  const Flag down = count > 2 ? wraps || (at > now.cursor && !back) : !now.lit;
  Whole row = now.lit ? at : (down ? 0 : count - 1);
  for (Whole step = 0; step < count && !now.lines[row].able; ++step)
    row = (row + (down ? 1 : count - 1)) % count;
  mark(level, row);
}
