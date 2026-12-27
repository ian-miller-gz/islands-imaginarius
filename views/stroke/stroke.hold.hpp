// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../viewport.hpp"

namespace PHOTO::VIEWS::STROKE {

struct Hold {
  enum Axis { OPEN, ACROSS, DOWN };
  VIEWPORT::Point from;
  Axis axis = OPEN;
};

auto held(Hold &hold, VIEWPORT::Point at, Float square) -> VIEWPORT::Point;

}  // namespace PHOTO::VIEWS::STROKE
