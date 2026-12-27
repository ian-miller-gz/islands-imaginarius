// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <algorithm>
#include <cmath>

#include "recipe.hpp"

namespace PHOTO::RECIPE::RANGE {

[[gnu::always_inline]] inline auto weights(Float sixth)
  -> std::array<Float, 6> {
  const auto weight = [sixth](Float middle) {
    const Float away = std::fabs(sixth - middle);
    const Float near = std::min(away, 6.0f - away);
    return std::clamp(1.5f - 2.0f * near, 0.0f, 1.0f);
  };
  return {weight(0), weight(1), weight(2), weight(3), weight(4), weight(5)};
}

}  // namespace PHOTO::RECIPE::RANGE
