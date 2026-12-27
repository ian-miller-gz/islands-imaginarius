// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "tools.figure.hpp"
#include "tools.pen.hpp"

namespace PHOTO::TOOLS::PEN {

struct Met {
  Deed deed = NOTHING;
  PATH::Near near;
};
auto met(const Hand &hand, Point at, double within, Chord chord) -> Met;

auto straight(Point from, Point to) -> Point;

}  // namespace PHOTO::TOOLS::PEN
