// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <algorithm>
#include <cmath>

#include "recipe.tone.hpp"

namespace PHOTO::RECIPE::PIXEL {

using TONE::Three;

constexpr Whole COUNT = PICTURE::SIDE * 4;

[[gnu::always_inline]] inline auto most(const Three &one) -> Float {
  return std::max(std::max(one.red, one.green), one.blue);
}

[[gnu::always_inline]] inline auto least(const Three &one) -> Float {
  return std::min(std::min(one.red, one.green), one.blue);
}

[[gnu::always_inline]] inline auto light(const Three &one) -> Float {
  return 0.30f * one.red + 0.59f * one.green + 0.11f * one.blue;
}

[[gnu::always_inline]] inline auto scaled(
  const Three &one, Float part, Float more = 0) -> Three {
  return {
    one.red * part + more, one.green * part + more, one.blue * part + more};
}

[[gnu::always_inline]] inline auto held(const Three &one) -> Three {
  const auto hold = [](Float value) { return std::clamp(value, 0.0f, 1.0f); };
  return {hold(one.red), hold(one.green), hold(one.blue)};
}

[[gnu::always_inline]] inline auto clipped(const Three &one, Float light)
  -> Three {
  const Float low = least(one), high = most(one);
  const Float below = std::max(light - low, 1e-6f);
  const Float above = std::max(high - light, 1e-6f);
  const Float under = low < 0.0f ? light / below : 1.0f;
  const Float over = high > 1.0f ? (1.0f - light) / above : 1.0f;
  const Float part = std::min(under, over);
  return held(scaled(one, part, light - light * part));
}

[[gnu::always_inline]] inline auto relit(const Three &one, Float light)
  -> Three {
  return clipped(scaled(one, 1.0f, light - PIXEL::light(one)), light);
}

struct Seen {
  Float most = 0, chroma = 0, sixth = 0;
};

[[gnu::always_inline]] inline auto seen(const Three &one) -> Seen {
  const Float high = most(one), chroma = high - least(one);
  const Float part = 1.0f / (chroma > 0.0f ? chroma : 1.0f);
  const Float red = (one.green - one.blue) * part;
  const Float green = (one.blue - one.red) * part + 2.0f;
  const Float blue = (one.red - one.green) * part + 4.0f;
  Float sixth = red < 0.0f ? red + 6.0f : red;
  sixth = high == one.blue ? blue : sixth;
  sixth = high == one.green ? green : sixth;
  return {high, chroma, chroma > 0.0f ? sixth : 0.0f};
}

[[gnu::always_inline]] inline auto turned(const Seen &seen, Float sixths)
  -> Three {
  Float to = seen.sixth + sixths;
  to += to < 0.0f ? 6.0f : 0.0f;
  to -= to >= 6.0f ? 6.0f : 0.0f;
  const auto channel = [&](Float from) {
    Float at = from + to;
    at -= at >= 6.0f ? 6.0f : 0.0f;
    const Float part = std::clamp(std::min(at, 4.0f - at), 0.0f, 1.0f);
    return seen.most - seen.chroma * part;
  };
  return {channel(5.0f), channel(3.0f), channel(1.0f)};
}

}  // namespace PHOTO::RECIPE::PIXEL
