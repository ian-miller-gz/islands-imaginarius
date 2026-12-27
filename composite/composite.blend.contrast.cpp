// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#pragma GCC optimize("no-trapping-math")
#include "composite.blend.each.hpp"

namespace BLEND = PHOTO::COMPOSITE::BLEND;

namespace {

[[gnu::always_inline]] constexpr auto root(Float value) -> Float {
  const Float half = 0.5f * value;
  Float turned = __builtin_bit_cast(
    Float, Word{0x5f3759df} - (__builtin_bit_cast(Word, value) >> 1));
  turned *= 1.5f - half * turned * turned;
  turned *= 1.5f - half * turned * turned;
  return value * turned;
}

}  // namespace

void BLEND::overlay(const Strip &under, const Strip &top, Strip &made) {
  each(under, top, made, [] [[gnu::always_inline]] (Float b, Float s) {
    return hardened(s, b);
  });
}

void BLEND::soft(const Strip &under, const Strip &top, Strip &made) {
  each(under, top, made, [] [[gnu::always_inline]] (Float b, Float s) {
    const Float dark = 2.0f * b * s + b * b * (1.0f - 2.0f * s);
    const Float light = 2.0f * b * (1.0f - s) + ::root(b) * (2.0f * s - 1.0f);
    return s <= 0.5f ? dark : light;
  });
}

void BLEND::hard(const Strip &under, const Strip &top, Strip &made) {
  each(under, top, made, [] [[gnu::always_inline]] (Float b, Float s) {
    return hardened(b, s);
  });
}

void BLEND::vivid(const Strip &under, const Strip &top, Strip &made) {
  each(under, top, made, [] [[gnu::always_inline]] (Float b, Float s) {
    const Float dark = burned(b, 2.0f * s);
    const Float light = dodged(b, 2.0f * s - 1.0f);
    return s <= 0.5f ? dark : light;
  });
}

void BLEND::linear(const Strip &under, const Strip &top, Strip &made) {
  each(under, top, made, [] [[gnu::always_inline]] (Float b, Float s) {
    return b + 2.0f * s - 1.0f;
  });
}

void BLEND::pin(const Strip &under, const Strip &top, Strip &made) {
  each(under, top, made, [] [[gnu::always_inline]] (Float b, Float s) {
    return greater(lesser(b, 2.0f * s), 2.0f * s - 1.0f);
  });
}

void BLEND::mix(const Strip &under, const Strip &top, Strip &made) {
  each(under, top, made, [] [[gnu::always_inline]] (Float b, Float s) {
    return b + s >= 1.0f - EDGE ? 1.0f : 0.0f;
  });
}
