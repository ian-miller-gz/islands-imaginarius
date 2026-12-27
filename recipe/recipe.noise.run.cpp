// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <bit>
#include <cmath>

#include "recipe.chance.hpp"
#include "recipe.noise.hpp"

namespace {
using namespace PHOTO;
using RECIPE::NOISE::Grain;
using RECIPE::NOISE::LONG;
using RECIPE::NOISE::Run;
using Word = std::uint32_t;

constexpr Word HALF = 0x3f3504f3, ROOT = 0x5f3759df;
constexpr Whole EXPONENT = 23;
constexpr Float TWO = 0.693147181f;
constexpr Float TURN = 6.283185307f;

auto logarithm(Float value) -> Float {
  const Word bits = std::bit_cast<Word>(value);
  const auto power = std::int32_t(bits - HALF) >> EXPONENT;
  const Float part = std::bit_cast<Float>(bits - (Word(power) << EXPONENT));
  const Float ratio = (part - 1.0f) / (part + 1.0f), square = ratio * ratio;
  const Float series =
    1.0f + square * (1.0f / 3 + square * (1.0f / 5 + square * (1.0f / 7)));
  return Float(power) * TWO + 2.0f * ratio * series;
}

auto root(Float value) -> Float {
  Float inverse =
    std::bit_cast<Float>(ROOT - (std::bit_cast<Word>(value) >> 1));
  inverse *= 1.5f - 0.5f * value * inverse * inverse;
  inverse *= 1.5f - 0.5f * value * inverse * inverse;
  return value * inverse;
}

auto cosine(Float turn) -> Float {
  const Float angle = (std::fabs(turn - 0.5f) - 0.25f) * TURN;
  const Float square = angle * angle;
  return angle *
         (1.0f -
          square / 6 *
            (1.0f - square / 20 * (1.0f - square / 42 * (1.0f - square / 72))));
}

}  // namespace

void PHOTO::RECIPE::NOISE::drawn(const Grain &grain, Word x, Word y, Run &to) {
  for (Word at = 0; at < LONG; ++at) to[at] = chance(x + at, y, grain.seed);
  if (grain.spread == UNIFORM) {
    for (Float &one : to) one = (2.0f * one - 1.0f) * grain.scale;
    return;
  }
  Run turns;
  for (Word at = 0; at < LONG; ++at)
    turns[at] = chance(x + at, y, grain.seed + 1);
  for (Whole at = 0; at < LONG; ++at)
    to[at] = ::root(-2.0f * ::logarithm(1.0f - to[at])) * ::cosine(turns[at]) *
             grain.scale;
}
