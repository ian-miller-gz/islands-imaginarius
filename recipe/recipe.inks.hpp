// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.parts.hpp"

namespace PHOTO::RECIPE::INKS {

constexpr Whole RANGES = 9;

struct Ink {
  Whole range = 0;
  TONE::Three less;
  Float black = 0;
};

struct Inks {
  Vector<Ink> inks;
  Flag relative = true;
};

void laid(const Inks &inks, PICTURE::Strip &strip);

}  // namespace PHOTO::RECIPE::INKS
