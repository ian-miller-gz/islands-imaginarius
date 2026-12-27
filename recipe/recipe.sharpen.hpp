// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <algorithm>

#include "recipe.blur.hpp"

namespace PHOTO::RECIPE::SHARPEN {

template <typename Act>
void beside(const Field &sharp, const Field &soft, Act act, Field &to) {
  constexpr Float LEAST = 1e-12f;
  const auto lay = [&](
                     const Vector<Float> &one, const Vector<Float> &other,
                     Vector<Float> &made) {
    for (Whole at = 0; at < one.size(); ++at) {
      const Float alpha = sharp.alpha[at];
      const Float here = one[at] / std::max(alpha, LEAST);
      const Float round = other[at] / std::max(soft.alpha[at], LEAST);
      made[at] = std::clamp(Float(act(here, round)), 0.0f, 1.0f) * alpha;
    }
  };
  lay(sharp.red, soft.red, to.red);
  lay(sharp.green, soft.green, to.green);
  lay(sharp.blue, soft.blue, to.blue);
  if (&to != &sharp) to.alpha = sharp.alpha;
}

struct Mask {
  Float amount = 0.5f, threshold = 0;
  auto operator()(Float here, Float round) const -> Float {
    const Float ramp = std::max(1.0f, threshold / 4.0f) / 255.0f;
    const Float apart = here - round, size = apart < 0.0f ? -apart : apart;
    const Float whole = threshold > 0.0f ? 0.0f : 1.0f;
    const Float share = (size - threshold / 255.0f) / ramp + whole;
    return here + amount * std::clamp(share, 0.0f, 1.0f) * apart;
  }
};

}  // namespace PHOTO::RECIPE::SHARPEN
