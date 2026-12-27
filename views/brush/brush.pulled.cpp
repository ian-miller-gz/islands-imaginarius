// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../views.sizing.hpp"

namespace {
using namespace PHOTO;

constexpr Float STILL = 3.0f;
constexpr Float PER_CENT = 0.5f;
constexpr Float LEAST = 1.0f, MOST = 5000.0f, WHOLE = 100.0f;

auto eased(Float by) -> Float {
  return std::copysign(std::max(std::abs(by) - ::STILL, 0.0f), by);
}

}  // namespace

auto PHOTO::VIEWS::SIZING::pulled(
  const Pulled &from, VIEWPORT::Point by, Float scale) -> Pulled {
  const Float across = ::eased(by.x), down = ::eased(by.y);
  Pulled made = from;
  if (across != 0.0f)
    made.size = std::round(from.size + 2.0f * across / scale);
  if (down != 0.0f)
    made.hardness = std::round(from.hardness + down * ::PER_CENT);
  return {
    std::clamp(made.size, ::LEAST, ::MOST),
    std::clamp(made.hardness, 0.0f, ::WHOLE)};
}
