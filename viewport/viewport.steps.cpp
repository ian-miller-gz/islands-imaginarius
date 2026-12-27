// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <iterator>

#include "viewport.hpp"

namespace {
using namespace PHOTO::VIEWPORT;

constexpr Float NEAR = 0.001f;
constexpr Float DOUBLED = 3.0f;
constexpr Whole DEEPEST = 5;

auto up(Float scale) -> Float {
  const auto *at = std::ranges::find_if(
    STEPS, [&](Float step) { return step > scale * (1.0f + ::NEAR); });
  return at == std::end(STEPS) ? MOST : *at;
}

auto down(Float scale) -> Float {
  const auto *at = std::ranges::find_if(
    STEPS, [&](Float step) { return step >= scale * (1.0f - ::NEAR); });
  return at == std::begin(STEPS) ? LEAST : *std::prev(at);
}

}  // namespace

auto PHOTO::VIEWPORT::held(Float scale) -> Float {
  return scale > LEAST ? std::min(scale, MOST) : LEAST;
}

auto PHOTO::VIEWPORT::stepped(Float scale, Integer turns) -> Float {
  Float now = held(scale);
  for (; turns > 0 && now < MOST; --turns) now = ::up(now);
  for (; turns < 0 && now > LEAST; ++turns) now = ::down(now);
  return now;
}

auto PHOTO::VIEWPORT::turned(Float scale, Float notches) -> Float {
  return held(held(scale) * std::exp2(notches / ::DOUBLED));
}

auto PHOTO::VIEWPORT::fit(Size picture, Span screen, Flag grown) -> Float {
  if (picture.w == 0 || picture.h == 0) return 1.0f;
  const Float scale =
    std::min(screen.w / Float(picture.w), screen.h / Float(picture.h));
  return held(grown ? scale : std::min(scale, 1.0f));
}

auto PHOTO::VIEWPORT::fill(Size picture, Span screen) -> Float {
  if (picture.w == 0 || picture.h == 0) return 1.0f;
  return held(
    std::max(screen.w / Float(picture.w), screen.h / Float(picture.h)));
}

auto PHOTO::VIEWPORT::level(Float scale) -> Whole {
  const Float halved = std::floor(std::log2(1.0f / held(scale)));
  return Whole(std::clamp(halved, 0.0f, Float(::DEEPEST)));
}
