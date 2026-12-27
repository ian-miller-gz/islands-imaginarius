// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "crop.hpp"

namespace PHOTO::VIEWS::CROP {

struct Pull {
  Flag stands = false;
  Stand from;
  TOOLS::HANDLES::Part part = TOOLS::HANDLES::OUTSIDE;
  Flag draws = false, rules = false;
  double unit = 1;
  Float clicked = -1.0f;
};

auto pull() -> Pull &;

auto spot(VIEWPORT::Point at) -> Spot;

auto made(const PRESS::Pull &press) -> Stand;

auto levelled(const PRESS::Pull &press) -> Stand;

}  // namespace PHOTO::VIEWS::CROP
