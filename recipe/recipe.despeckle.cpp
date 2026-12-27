// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "recipe.halo.hpp"
#include "recipe.median.hpp"

namespace {
using namespace PHOTO;
using RECIPE::Field;

constexpr Float FLAT = 20.0f, EDGE = 60.0f;

constexpr Float CLEAR = -1.0f;

auto lights(const Field &from) -> Vector<Float> {
  Vector<Float> made(from.alpha.size());
  for (Whole at = 0; at < made.size(); ++at) {
    const Float alpha = from.alpha[at];
    const Float sum =
      0.30f * from.red[at] + 0.59f * from.green[at] + 0.11f * from.blue[at];
    made[at] = alpha > 0.0f ? sum / alpha * 255.0f : CLEAR;
  }
  return made;
}

auto slope(const Float *light, Whole wide) -> Float {
  const Float own = *light;
  const auto one = [&](const Float *place) {
    return *place == CLEAR ? own : *place;
  };
  const Float *north = light - wide, *south = light + wide;
  const Float northwest = one(north - 1), northeast = one(north + 1);
  const Float southwest = one(south - 1), southeast = one(south + 1);
  const Float across = northeast + 2.0f * one(light + 1) + southeast -
                       northwest - 2.0f * one(light - 1) - southwest;
  const Float down = southwest + 2.0f * one(south) + southeast - northwest -
                     2.0f * one(north) - northeast;
  return std::sqrt(across * across + down * down) / 4.0f;
}

auto mended(Float slope) -> Float {
  const Float part = std::clamp((slope - FLAT) / (EDGE - FLAT), 0.0f, 1.0f);
  return 1.0f - part * part * (3.0f - 2.0f * part);
}

void despeckled(const Field &from, Field &to) {
  RECIPE::MEDIAN::laid(from, 1, to);
  const Whole across = Whole(to.window.to.x - to.window.from.x);
  const Whole wide = across + 2;
  const Vector<Float> light = ::lights(from);
  for (Whole at = 0; at < to.alpha.size(); ++at) {
    if (to.alpha[at] <= 0.0f) continue;
    const Whole place = (at / across + 1) * wide + at % across + 1;
    const Float part = ::mended(::slope(&light[place], wide));
    const auto mix = [&](const Vector<Float> &old, Vector<Float> &made) {
      made[at] = old[place] + (made[at] - old[place]) * part;
    };
    mix(from.red, to.red);
    mix(from.green, to.green);
    mix(from.blue, to.blue);
  }
}

auto halo(const RECIPE::Place &place) -> Whole {
  return RECIPE::shortened(1.0f, place.level);
}

auto need(
  const PICTURE::Recipe &, const PICTURE::Window &to,
  const RECIPE::Place &place) -> PICTURE::Window {
  return RECIPE::grown(to, ::halo(place));
}

auto kernel(const PICTURE::Recipe &, const RECIPE::Place &place)
  -> RECIPE::Kernel {
  if (::halo(place) > 0) return ::despeckled;
  return [](const Field &from, Field &to) { to = from; };
}

const Flag filed = RECIPE::offer(
  {.sheet = {.name = "despeckle", .title = "despeckle.title", .fields = {}},
   .use = RECIPE::SPREAD,
   .menu = "filter.noise",
   .rank = 20,
   .kernel = ::kernel,
   .need = ::need});

}  // namespace
