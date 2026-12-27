// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <numbers>

#include "tools.crop.hpp"

auto PHOTO::TOOLS::CROP::straightened(Spot from, Spot to) -> double {
  const double angle =
    std::atan2(to.y - from.y, to.x - from.x) * 180 / std::numbers::pi;
  return angle - std::round(angle / 90) * 90;
}
