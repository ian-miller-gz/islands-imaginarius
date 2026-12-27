// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.lines.hpp"

namespace PHOTO::RECIPE::RADIAL {

struct Round {
  LINES::Spot middle;
  double toward = 0;
};

auto spun(const Round &round, double degrees) -> LINES::Way;

auto zoomed(const Round &round, double part) -> LINES::Way;

auto turn(const LINES::Spot &away) -> double;

}  // namespace PHOTO::RECIPE::RADIAL
