// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.hpp"

namespace PHOTO::RECIPE::TONE {

struct Three {
  Float red = 0, green = 0, blue = 0;
};

auto luminosity(const Three &colour) -> Float;

auto clipped(Three colour) -> Three;

auto relit(Three colour, Float luminosity) -> Three;

auto linear(Float encoded) -> Float;
auto encoded(Float linear) -> Float;

auto bias(Float value, Float middle) -> Float;

struct Hue {
  Float sixth = 0;
  Float chroma = 0;
  Float light = 0;
};

auto hue(const Three &colour) -> Hue;

auto turned(const Three &colour, Float sixths) -> Three;

auto each(std::function<Three(const Three &)> turn) -> PICTURE::Point;

}  // namespace PHOTO::RECIPE::TONE
