// SPDX-License-Identifier: AGPL-3.0-or-later
#include "stroke.hold.hpp"

#include <cmath>

auto PHOTO::VIEWS::STROKE::held(Hold &hold, VIEWPORT::Point at, Float square)
  -> VIEWPORT::Point {
  const Float across = std::abs(at.x - hold.from.x);
  const Float down = std::abs(at.y - hold.from.y);
  if (hold.axis == Hold::OPEN && (across > square || down > square))
    hold.axis = across >= down ? Hold::ACROSS : Hold::DOWN;
  if (hold.axis == Hold::OPEN) return hold.from;
  return hold.axis == Hold::ACROSS ? VIEWPORT::Point{at.x, hold.from.y}
                                   : VIEWPORT::Point{hold.from.x, at.y};
}
