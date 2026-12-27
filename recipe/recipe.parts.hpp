// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.pixel.hpp"

namespace PHOTO::RECIPE::PARTS {

enum Range { REDS, YELLOWS, GREENS, CYANS, BLUES, MAGENTAS };

using Parts = std::array<Float, 6>;

[[gnu::always_inline]] inline auto parts(const TONE::Three &one) -> Parts {
  const auto [red, green, blue] = one;
  const auto over = [](Float value) { return std::max(value, 0.0f); };
  return {over(red - std::max(green, blue)), over(std::min(red, green) - blue),
          over(green - std::max(red, blue)), over(std::min(green, blue) - red),
          over(blue - std::max(red, green)), over(std::min(red, blue) - green)};
}

}  // namespace PHOTO::RECIPE::PARTS
