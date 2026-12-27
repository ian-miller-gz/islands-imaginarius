// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include "raised.menu.internal.hpp"
#include "raised.menu.watch.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::MENU;

void taken(Level level, Whole row) {
  const Standing &now = state(level);
  const STRING::Hot whose = now.name;
  const Flag filed = now.filed;
  const Line line = now.lines[row];
  if (!line.able) return;
  if (*line.leads != '\0') {
    if (level == FIRST && lead(row)) return light();
    return MENU::raise(line.leads, RAISED::Control(GET::raiser()));
  }
  lower();
  if (!filed) return answer(whose, row);
  if (line.act != nullptr) act({.id = line.id, .act = line.act});
  if (line.take != nullptr) line.take(line.item);
}

auto acted() -> Flag {
  for (const Level level : {SECOND, FIRST}) {
    if (!stands(level)) continue;
    if (const Whole row = pressed(level); row < state(level).lines.size()) {
      ::taken(level, row);
      return true;
    }
  }
  return false;
}

void renewed(Level level) {
  Standing &now = state(level);
  if (!stands(level)) return;
  if (now.filed) now.lines = lines(now.name);
  now.cursor = std::min(now.cursor, std::max(now.lines.size(), Whole{1}) - 1);
  settle(level);
}

auto held() -> Flag {
  const Standing &second = state(SECOND);
  const Vector<Line> &rows = state(FIRST).lines;
  return second.row < rows.size() &&
         std::string_view(rows[second.row].leads) == second.name;
}

}  // namespace

auto PHOTO::VIEWS::MENU::over(GUI::Position at) -> STRING::Hot {
  for (const Level level : {SECOND, FIRST})
    if (stands(level) && RAISED::holds(box(level), at)) return PAGES[level];
  return "";
}

auto PHOTO::VIEWS::MENU::turn(const RAISED::Press &press) -> Flag {
  if (!stands(FIRST)) return false;
  if (::acted()) return true;
  const Flag inside = press.stands && *over(press.at) != '\0';
  if (!inside && RAISED::outside(state(FIRST).hung, press)) lower();
  if (!stands(FIRST)) return false;
  follow(stands(SECOND) ? SECOND : FIRST);
  rest();
  ::renewed(FIRST);
  if (stands(SECOND) && !::held()) clear(SECOND);
  ::renewed(SECOND);
  return inside;
}
