// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>
#include <utility>

#include "recipe.tone.hpp"

namespace {
using namespace PHOTO;

auto share(Float away) -> Float {
  const Float round = away - 6.0f * std::floor(away / 6.0f);
  return std::clamp(std::abs(round - 3.0f) - 1.0f, 0.0f, 1.0f);
}

}  // namespace

auto PHOTO::RECIPE::TONE::hue(const Three &colour) -> Hue {
  const auto &[red, green, blue] = colour;
  const Float most = std::max({red, green, blue});
  const Float least = std::min({red, green, blue});
  Hue made = {0, most - least, (most + least) / 2.0f};
  if (made.chroma <= 0.0f) return made;
  if (most == red)
    made.sixth = (green - blue) / made.chroma;
  else if (most == green)
    made.sixth = (blue - red) / made.chroma + 2.0f;
  else
    made.sixth = (red - green) / made.chroma + 4.0f;
  if (made.sixth < 0.0f) made.sixth += 6.0f;
  return made;
}

auto PHOTO::RECIPE::TONE::turned(const Three &colour, Float sixths) -> Three {
  const Hue from = hue(colour);
  const Float sixth = from.sixth + sixths;
  const Float least = from.light - from.chroma / 2.0f;
  return {
    least + from.chroma * ::share(sixth),
    least + from.chroma * ::share(sixth - 2.0f),
    least + from.chroma * ::share(sixth - 4.0f)};
}

auto PHOTO::RECIPE::TONE::each(std::function<Three(const Three &)> turn)
  -> PICTURE::Point {
  return [turn = std::move(turn)](PICTURE::Strip &strip) {
    for (Whole one = 0; one < strip.red.size(); ++one) {
      const Three made =
        turn({strip.red[one], strip.green[one], strip.blue[one]});
      strip.red[one] = made.red;
      strip.green[one] = made.green;
      strip.blue[one] = made.blue;
    }
  };
}
