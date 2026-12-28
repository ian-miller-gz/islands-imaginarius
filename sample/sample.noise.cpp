// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cstdint>

#include "sample.scene.hpp"

namespace {
using namespace PHOTO::SAMPLE;
using PHOTO::Wide;

constexpr std::uint32_t ACROSS = 374761393U, DOWN = 668265263U;
constexpr std::uint32_t STIR = 1274126177U;
constexpr Whole FIRST = 13, SECOND = 16, OCTAVES = 5;
constexpr Float ALL = 4294967296.0f, HALF = 0.5f;

auto curved(Float part) -> Float { return part * part * (3.0f - 2.0f * part); }

auto along(Float from, Float to, Float part) -> Float {
  return from + (to - from) * part;
}

auto floored(Float value) -> Wide {
  const Wide whole = Wide(value);
  return whole - (Float(whole) > value ? 1 : 0);
}

auto smooth(Float x, Float y) -> Float {
  const Wide i = ::floored(x), j = ::floored(y);
  const Float across = ::curved(x - Float(i)), down = ::curved(y - Float(j));
  const Float upper = ::along(chance(i, j), chance(i + 1, j), across);
  const Float lower = ::along(chance(i, j + 1), chance(i + 1, j + 1), across);
  return ::along(upper, lower, down);
}

}  // namespace

auto PHOTO::SAMPLE::chance(Wide x, Wide y) -> Float {
  std::uint32_t mix =
    std::uint32_t(x) * ::ACROSS + std::uint32_t(y) * ::DOWN + ::STIR;
  mix = (mix ^ mix >> ::FIRST) * ::STIR;
  return Float(mix ^ mix >> ::SECOND) / ::ALL;
}

auto PHOTO::SAMPLE::cloudy(Float x, Float y) -> Float {
  Float sum = 0.0f, weight = ::HALF;
  for (Whole octave = 0; octave < ::OCTAVES; ++octave) {
    sum += weight * ::smooth(x, y);
    weight *= ::HALF;
    x = x * 2.0f + 17.3f;
    y = y * 2.0f + 9.1f;
  }
  return sum;
}

auto PHOTO::SAMPLE::eased(Float from, Float to, Float value) -> Float {
  return ::curved(std::clamp((value - from) / (to - from), 0.0f, 1.0f));
}

auto PHOTO::SAMPLE::mixed(const Light &one, const Light &other, Float part)
  -> Light {
  return {
    ::along(one.red, other.red, part), ::along(one.green, other.green, part),
    ::along(one.blue, other.blue, part), ::along(one.alpha, other.alpha, part)};
}

auto PHOTO::SAMPLE::laid(const Light &light, const Light &over) -> Light {
  Light sum = mixed(light, over, over.alpha);
  sum.alpha = 1.0f;
  return sum;
}
