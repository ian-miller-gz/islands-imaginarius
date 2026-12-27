// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "recipe.tone.hpp"

#include <algorithm>
#include <cmath>

namespace {
using namespace PHOTO;
using RECIPE::TONE::Three;

auto drawn(const Three &colour, Float light, Float part) -> Three {
  return {
    light + (colour.red - light) * part, light + (colour.green - light) * part,
    light + (colour.blue - light) * part};
}

}  // namespace

auto PHOTO::RECIPE::TONE::luminosity(const Three &colour) -> Float {
  return 0.30f * colour.red + 0.59f * colour.green + 0.11f * colour.blue;
}

auto PHOTO::RECIPE::TONE::clipped(Three colour) -> Three {
  const Float light = luminosity(colour);
  const Float least = std::min({colour.red, colour.green, colour.blue});
  const Float most = std::max({colour.red, colour.green, colour.blue});
  if (least < 0.0f && light > least)
    colour = ::drawn(colour, light, light / (light - least));
  if (most > 1.0f && most > light)
    colour = ::drawn(colour, light, (1.0f - light) / (most - light));
  return colour;
}

auto PHOTO::RECIPE::TONE::relit(Three colour, Float luminosity) -> Three {
  const Float more = luminosity - TONE::luminosity(colour);
  return clipped({colour.red + more, colour.green + more, colour.blue + more});
}

auto PHOTO::RECIPE::TONE::linear(Float encoded) -> Float {
  if (encoded <= 0.04045f) return encoded / 12.92f;
  return std::pow((encoded + 0.055f) / 1.055f, 2.4f);
}

auto PHOTO::RECIPE::TONE::encoded(Float linear) -> Float {
  if (linear <= 0.0031308f) return linear * 12.92f;
  return 1.055f * std::pow(linear, 1.0f / 2.4f) - 0.055f;
}

auto PHOTO::RECIPE::TONE::bias(Float value, Float middle) -> Float {
  return value / ((1.0f / middle - 2.0f) * (1.0f - value) + 1.0f);
}
