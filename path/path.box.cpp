// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "path.internal.hpp"

auto PHOTO::PATH::box(const Flat &flat) -> PICTURE::Window {
  Point least{FAR, FAR}, most{-FAR, -FAR};
  for (const Loop &loop : flat)
    for (const Point &point : loop.points) {
      least = {std::min(least.x, point.x), std::min(least.y, point.y)};
      most = {std::max(most.x, point.x), std::max(most.y, point.y)};
    }
  if (least.x > most.x || least.y > most.y) return {};
  const auto low = [](double at) {
    return Integer(std::floor(std::max(at, -FAR))) - 1;
  };
  const auto high = [](double at) {
    return Integer(std::ceil(std::min(at, FAR))) + 1;
  };
  return {{low(least.x), low(least.y)}, {high(most.x), high(most.y)}};
}
