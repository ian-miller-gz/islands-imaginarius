// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.pixel.hpp"

namespace PHOTO::RECIPE::HUE {

struct Shift {
  Float turn = 0, saturation = 0, lightness = 0;
};

[[gnu::always_inline]] inline auto lit(const TONE::Three &one, Float lightness)
  -> TONE::Three {
  return PIXEL::held(
    PIXEL::scaled(one, 1.0f - std::fabs(lightness), std::max(lightness, 0.0f)));
}

[[gnu::always_inline]] inline auto shifted(
  const PIXEL::Seen &seen, const Shift &by) -> TONE::Three {
  const Float light = seen.most - seen.chroma / 2.0f;
  const Float room = 2.0f * std::min(light, 1.0f - light);
  const Float full = room / (seen.chroma > 0.0f ? seen.chroma : 1.0f);
  const Float more = 1.0f / std::max(1.0f - by.saturation, 1e-6f);
  const Float part =
    by.saturation < 0.0f ? 1.0f + by.saturation : std::min(more, full);
  const TONE::Three turned = PIXEL::turned(seen, by.turn);
  return lit(PIXEL::scaled(turned, part, light - light * part), by.lightness);
}

}  // namespace PHOTO::RECIPE::HUE
