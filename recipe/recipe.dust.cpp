// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "recipe.median.hpp"

namespace {
using namespace PHOTO;
using RECIPE::Field;

constexpr Float RAMP = 4.0f;

auto mended(Float gap, Float alpha, Float threshold) -> Float {
  if (alpha <= 0.0f || threshold <= 0.0f) return 1.0f;
  return std::clamp((gap / alpha * 255.0f - threshold) / RAMP, 0.0f, 1.0f);
}

void mix(const Field &from, Float threshold, Field &to) {
  for (Whole at = 0; at < to.alpha.size(); ++at) {
    const Float red = to.red[at] - from.red[at];
    const Float green = to.green[at] - from.green[at];
    const Float blue = to.blue[at] - from.blue[at];
    const Float gap =
      std::max({std::fabs(red), std::fabs(green), std::fabs(blue)});
    const Float part = ::mended(gap, to.alpha[at], threshold);
    if (part >= 1.0f) continue;
    to.red[at] = from.red[at] + red * part;
    to.green[at] = from.green[at] + green * part;
    to.blue[at] = from.blue[at] + blue * part;
  }
}

auto gather(const PICTURE::Recipe &recipe, const RECIPE::Place &place)
  -> RECIPE::Gather {
  const Float radius =
    RECIPE::told(recipe, "radius") / Float(Whole{1} << place.level);
  const Float threshold = RECIPE::told(recipe, "threshold");
  return [radius, threshold](RECIPE::Reader &from, Field &to) {
    RECIPE::MEDIAN::gathered(from, radius, to);
    if (threshold <= 0.0f) return;
    Field given;
    RECIPE::read(from, 0, to.window, given);
    ::mix(given, threshold, to);
  };
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "dust",
      .title = "dust.title",
      .fields =
        {{.id = "radius", .least = 1, .most = 100, .resting = 1, .bend = 3},
         {.id = "threshold", .most = 255}}},
   .use = RECIPE::SPREAD,
   .menu = "filter.noise",
   .rank = 30,
   .gather = ::gather});

}  // namespace
