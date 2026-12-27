// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "composite.blend.mixes.hpp"

namespace PHOTO::COMPOSITE::BLEND {

constexpr Float EDGE = 1e-4f;
constexpr Float LEAST = 1e-6f;

using Plane = std::array<Float, BATCH>;

[[gnu::always_inline]] constexpr auto lesser(Float one, Float other) -> Float {
  return one < other ? one : other;
}

[[gnu::always_inline]] constexpr auto greater(Float one, Float other) -> Float {
  return one > other ? one : other;
}

[[gnu::always_inline]] constexpr auto held(Float part) -> Float {
  return lesser(greater(part, 0.0f), 1.0f);
}

[[gnu::always_inline]] constexpr auto hardened(Float under, Float top)
  -> Float {
  const Float dark = 2.0f * under * top;
  const Float light = 1.0f - 2.0f * (1.0f - under) * (1.0f - top);
  return top <= 0.5f ? dark : light;
}

[[gnu::always_inline]] constexpr auto burned(Float under, Float top) -> Float {
  const Float made = 1.0f - lesser((1.0f - under) / greater(top, LEAST), 1.0f);
  return under >= 1.0f - EDGE ? 1.0f : made;
}

[[gnu::always_inline]] constexpr auto dodged(Float under, Float top) -> Float {
  const Float made = lesser(under / greater(1.0f - top, LEAST), 1.0f);
  return under <= EDGE ? 0.0f : made;
}

template <typename One>
void plane(const Plane &under, const Plane &top, Plane &made, One one) {
  const Float *below = under.data();
  const Float *above = top.data();
  Float *to = made.data();
#pragma GCC ivdep
  for (Whole at = 0; at < BATCH; ++at) to[at] = held(one(below[at], above[at]));
}

template <typename One>
void each(const Strip &under, const Strip &top, Strip &made, One one) {
  plane(under.red, top.red, made.red, one);
  plane(under.green, top.green, made.green, one);
  plane(under.blue, top.blue, made.blue, one);
}

}  // namespace PHOTO::COMPOSITE::BLEND
