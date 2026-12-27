// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../views.room.hpp"

namespace PHOTO::VIEWS::RAISED {

enum Seat { BESIDE, COLUMN, CENTRE, ASIDE, CANVAS };

auto seat(
  const ROOM::Box &control, Float wide, Float deep, const ROOM::Box &whole,
  Seat seat) -> ROOM::Box;

auto within(const ROOM::Box &box, const ROOM::Box &whole) -> ROOM::Box;

auto instead(
  const ROOM::Box &last, Float wide, Float deep, const ROOM::Box &whole)
  -> ROOM::Box;

}  // namespace PHOTO::VIEWS::RAISED
