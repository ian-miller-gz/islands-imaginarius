// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "../../align.hpp"
#include "../views.snap.hpp"
#include "move.pull.hpp"

using namespace PHOTO;

auto PHOTO::VIEWS::MOVE::gone(const Pulled &now) -> PICTURE::Cell {
  const Flag straight = now.press.now.shift;
  const PICTURE::Cell to = VIEWPORT::cell(now.press.to);
  const PICTURE::Cell by =
    TOOLS::MOVE::held(to.x - now.from.x, to.y - now.from.y, straight);
  if (!POSED::GET::ready()) return by;
  const TOOLS::POSE::Held &held = POSED::GET::held();
  if (PHOTO::ALIGN::empty(held.box)) return by;
  const SNAP::Ways ways = !straight   ? SNAP::BOTH
                          : by.y == 0 ? SNAP::ACROSS
                                      : SNAP::DOWN;
  const auto [x, y] = SNAP::moved(
    now.press.region, held.box, {Float(by.x), Float(by.y)}, held.layers, ways);
  return {Integer(std::lround(x)), Integer(std::lround(y))};
}
