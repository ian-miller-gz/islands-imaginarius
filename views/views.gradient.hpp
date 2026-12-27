// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.ramp.hpp"

namespace PHOTO::VIEWS::GRADIENT {

constexpr STRING::Hot NAME = "gradient";
using RECIPE::GRADIENT::Ends;

struct Choice {
  RAMP::Whose whose = RAMP::BOTH;
  RAMP::Ramp own = RAMP::worn(RAMP::OWN, RAMP::ready()[2].ramp);
  RECIPE::GRADIENT::Form form = RECIPE::GRADIENT::LINEAR;
  PICTURE::Blend blend = PICTURE::NORMAL;
  Whole opacity = 100;
  Flag reverse = false, dither = true;
  Flag clear = true;
};

void choose(const Choice &choice);

struct Told {
  Ends ends;
  Flag stands = false;
  Whole frames = 0;
  Float seconds = 0.0f;
};

namespace GET {

auto choice() -> const Choice &;

auto told() -> const Told &;

}  // namespace GET

}  // namespace PHOTO::VIEWS::GRADIENT
