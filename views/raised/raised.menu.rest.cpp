// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../views.frame.hpp"
#include "raised.menu.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::MENU;

Rest rested;
Float now = 0.0f;
GUI::Position last;
Flag lies = true;

auto spot() -> GUI::Position {
  const GUI::Handle second = FACE::GET::page(PAGES[SECOND]);
  const Flag inside = stands(SECOND) && GUI::GET::claimed() == second;
  return GUI::GET::spot(inside ? second : FACE::GET::page(PAGES[FIRST]));
}

auto fresh() -> Flag { return GUI::GET::polls() - state(FIRST).hung.born <= 2; }

auto second(GUI::Position at) -> Flag {
  return stands(SECOND) && RAISED::holds(box(SECOND), at);
}

auto aimed(Level level, GUI::Position at) -> Whole {
  const ROOM::Box &whole = box(level);
  if (!stands(level) || !RAISED::holds(whole, at)) return NONE;
  const Float down = std::floor((at.y - whole.y - AIR) / PITCH);
  const Whole above =
    GUI::GET::first(FACE::GET::page(PAGES[level]), ROWS[level]);
  const Whole row = above + Whole(std::max(down, 0.0f));
  return down < 0.0f || row >= state(level).lines.size() ? NONE : row;
}

void marked(GUI::Position at, Whole row) {
  if (::second(at)) {
    mark(SECOND, ::aimed(SECOND, at));
    return mark(FIRST, state(SECOND).row);
  }
  if (row != NONE)
    mark(FIRST, row);
  else if (!stands(SECOND))
    state(FIRST).lit = false;
}

}  // namespace

auto PHOTO::VIEWS::MENU::GET::under() -> Whole {
  const GUI::Position at = ::spot();
  return ::second(at) ? NONE : ::aimed(FIRST, at);
}

void PHOTO::VIEWS::MENU::still() {
  ::lies = true;
  ::rested = {};
}

void PHOTO::VIEWS::MENU::rest() {
  ::now += VIEWS::GET::seconds();
  const GUI::Position at = ::spot();
  if (::fresh()) ::last = at;
  ::lies = ::lies && at == ::last;
  if (::lies) return;
  const Whole row = GET::under();
  if (row != ::rested.row) ::rested = {row, ::now};
  if (at != ::last) ::marked(at, row);
  ::last = at;
  const Flag away = row != state(SECOND).row && closes(::rested, ::now);
  if (stands(SECOND) && away) clear(SECOND);
  if (!stands(SECOND) && opens(::rested, ::now)) static_cast<void>(lead(row));
}
