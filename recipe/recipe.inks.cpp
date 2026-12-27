// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "recipe.inks.hpp"

namespace {
using namespace PHOTO;
using RECIPE::INKS::Ink;
using Plane = std::array<Float, RECIPE::PIXEL::COUNT>;
using Weights = std::array<Plane, RECIPE::INKS::RANGES>;

constexpr Float HALF = 0.5f;

void weighed(const PICTURE::Strip &strip, Weights &weights) {
  for (Whole at = 0; at < RECIPE::PIXEL::COUNT; ++at) {
    const RECIPE::TONE::Three one = {
      strip.red[at], strip.green[at], strip.blue[at]};
    const auto parts = RECIPE::PARTS::parts(one);
    for (Whole range = 0; range < parts.size(); ++range)
      weights[range][at] = parts[range];
    const Float most = RECIPE::PIXEL::most(one);
    const Float least = RECIPE::PIXEL::least(one);
    weights[6][at] = std::max(2.0f * (least - ::HALF), 0.0f);
    weights[7][at] =
      1.0f - std::fabs(most - ::HALF) - std::fabs(least - ::HALF);
    weights[8][at] = std::max(2.0f * (::HALF - most), 0.0f);
  }
}

struct Pull {
  Float to = 0;
  Float relative = 0;
};

void added(const Plane &from, const Plane &weight, Pull pull, Plane &sum) {
  for (Whole at = 0; at < from.size(); ++at) {
    const Float value = from[at], rest = 1.0f - value;
    const Float change = pull.to * (1.0f - pull.relative * value);
    sum[at] += std::clamp(change, -value, rest) * weight[at];
  }
}

void held(Plane &plane, const Plane &sum) {
  for (Whole at = 0; at < plane.size(); ++at)
    plane[at] = std::clamp(plane[at] + sum[at], 0.0f, 1.0f);
}

}  // namespace

void PHOTO::RECIPE::INKS::laid(const Inks &inks, PICTURE::Strip &strip) {
  ::Weights weights;
  ::weighed(strip, weights);
  ::Plane red{}, green{}, blue{};
  const Float relative = inks.relative ? 1.0f : 0.0f;
  for (const Ink &ink : inks.inks) {
    const ::Plane &weight = weights[ink.range];
    const auto pull = [&](Float less) {
      return ::Pull{(-1.0f - less) * ink.black - less, relative};
    };
    ::added(strip.red, weight, pull(ink.less.red), red);
    ::added(strip.green, weight, pull(ink.less.green), green);
    ::added(strip.blue, weight, pull(ink.less.blue), blue);
  }
  ::held(strip.red, red);
  ::held(strip.green, green);
  ::held(strip.blue, blue);
}
