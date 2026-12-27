// SPDX-License-Identifier: AGPL-3.0-or-later
#include "raised.menu.beside.hpp"

#include <algorithm>
#include <cmath>

namespace {
constexpr Float OVER = 1.0f, SOON = 0.15f, LATER = 0.25f;
}

auto PHOTO::VIEWS::MENU::placed(
  const ROOM::Box &row, const ROOM::Box &first, Float wide, Float deep,
  const ROOM::Box &room) -> ROOM::Box {
  const Float east = first.x + first.w - ::OVER;
  const Float west = first.x - wide + ::OVER;
  const Flag fits = east + wide <= room.x + room.w || west < room.x;
  return RAISED::within(
    {std::round(fits ? east : west), std::round(row.y - AIR), wide,
     std::min(deep, room.h)},
    room);
}

auto PHOTO::VIEWS::MENU::opens(const Rest &rest, Float now) -> Flag {
  return rest.row != NONE && now - rest.since >= ::SOON;
}

auto PHOTO::VIEWS::MENU::closes(const Rest &rest, Float now) -> Flag {
  return rest.row != NONE && now - rest.since >= ::LATER;
}
