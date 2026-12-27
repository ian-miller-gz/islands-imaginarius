// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "raised.menu.internal.hpp"

namespace {
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::MENU;

auto seated(const GUI::Extent &whole) -> ROOM::Box {
  const ROOM::Box &first = box(FIRST);
  const Whole above =
    GUI::GET::first(FACE::GET::page(PAGES[FIRST]), ROWS[FIRST]);
  const Float down = Float(state(SECOND).row) - Float(above);
  return placed(
    {first.x, first.y + AIR + down * PITCH, first.w, PITCH}, first, whole.w,
    whole.h, RAISED::room());
}

}  // namespace

void PHOTO::VIEWS::MENU::settle(Level level) {
  Standing &now = state(level);
  const GUI::Extent whole = size(now.lines);
  if (level == SECOND)
    now.hung.box = ::seated(whole);
  else
    RAISED::hang(now.hung, whole.w, std::min(whole.h, RAISED::room().h));
  lay(level);
}
