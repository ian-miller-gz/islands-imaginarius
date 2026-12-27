// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "tools.crop.hpp"

using namespace PHOTO;

namespace {

auto middle(double at, double length) -> double {
  return std::round(at - length / 2) + length / 2;
}

}  // namespace

auto PHOTO::TOOLS::CROP::even(const Crop &crop) -> Crop {
  if (crop.angle != 0) return crop;
  const double w = std::max(std::round(crop.w), 1.0);
  const double h = std::max(std::round(crop.h), 1.0);
  return {{::middle(crop.middle.x, w), ::middle(crop.middle.y, h)}, w, h, 0};
}
