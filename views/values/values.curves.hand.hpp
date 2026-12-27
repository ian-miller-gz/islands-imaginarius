// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../recipe.hpp"

namespace PHOTO::VIEWS::VALUES::CURVES {

using RECIPE::CURVE::Knot;
using RECIPE::CURVE::Knots;

struct Stroke {
  Knot at;
  Float reach = 0;
  Float room = 0;
  Flag pressed = false, held = false, lifted = false;
};

struct Hold {
  Whole knot = NONE;
  Flag stands = false;
  Flag turned = false;
  Flag full = false;
  Knots from;
  Whole taken = NONE;
  Knot beside;
};

auto drawn(Hold &hold, const Knots &now, const Stroke &stroke) -> Knots;

auto thrown(Hold &hold, const Knots &now) -> Knots;

}  // namespace PHOTO::VIEWS::VALUES::CURVES
