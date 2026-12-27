// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../palette.hpp"
#include "../picture.hpp"

namespace PHOTO::RECIPE::HUE {

struct Bars {
  Vector<PALETTE::Colour> before, after;
};

auto bars(const PICTURE::Recipe &recipe, Whole wide, Float middle = 180.0f)
  -> Bars;

}  // namespace PHOTO::RECIPE::HUE
