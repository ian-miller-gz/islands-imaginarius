// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>
#include <utility>

#include "recipe.blur.surface.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE::SURFACE;
using PICTURE::Window;
using RECIPE::Field;

constexpr Float DIRECT = 7.5f, WIDE = 20, FULL = 255;
constexpr Integer BLOCK = 128;

auto straight(const Field &from, const Vector<Float> &plane) -> Source {
  Source made{from.window, plane, from.alpha};
  for (Whole at = 0; at < plane.size(); ++at)
    made.levels[at] *= from.alpha[at] > 0.0f ? ::FULL / from.alpha[at] : 0.0f;
  return made;
}

void put(
  const Vector<Float> &made, const Window &window, const Field &to,
  Vector<Float> &plane) {
  const auto &[from, last] = to.window;
  const Whole row = Whole(last.x - from.x);
  Whole one = 0;
  for (Integer y = window.from.y; y < window.to.y; ++y)
    for (Integer x = window.from.x; x < window.to.x; ++x, ++one) {
      const Whole at = Whole(y - from.y) * row + Whole(x - from.x);
      plane[at] = made[one] / ::FULL * to.alpha[at];
    }
}

void lay(const Source &from, const Reach &reach, Field &to, auto &plane) {
  const auto [first, last] = to.window;
  const Flag grid = reach.radius >= ::DIRECT;
  for (Integer y = first.y; y < last.y; y += ::BLOCK)
    for (Integer x = first.x; x < last.x; x += ::BLOCK) {
      const Window window{
        {x, y}, {std::min(x + ::BLOCK, last.x), std::min(y + ::BLOCK, last.y)}};
      ::put(
        grid ? gridded(from, reach, window) : direct(from, reach, window),
        window, to, plane);
    }
}

auto gather(const PICTURE::Recipe &recipe, const RECIPE::Place &place)
  -> RECIPE::Gather {
  const Reach reach{
    RECIPE::BLUR::shrunk(RECIPE::told(recipe, "radius"), place.level),
    2.5f * RECIPE::told(recipe, "threshold")};
  return [reach](RECIPE::Reader &from, Field &to) {
    Field near;
    const Flag grid = reach.radius >= ::DIRECT;
    const Whole halo = Whole(std::lround(reach.radius));
    read(
      from, 0,
      grid ? need(to.window, reach) : RECIPE::BLUR::grown(to.window, 0, halo),
      near);
    RECIPE::BLUR::enlarged(near, 0, to);
    ::lay(::straight(near, near.red), reach, to, to.red);
    ::lay(::straight(near, near.green), reach, to, to.green);
    ::lay(::straight(near, near.blue), reach, to, to.blue);
    if (reach.radius > ::WIDE) RECIPE::BLUR::grained(to);
  };
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "blur.surface",
      .title = "blur.surface.title",
      .fields =
        {{.id = "radius", .least = 1, .most = 100, .resting = 5},
         {.id = "threshold", .least = 2, .most = 255, .resting = 15}}},
   .use = RECIPE::SPREAD,
   .menu = "filter.blur",
   .rank = 50,
   .gather = ::gather});

}  // namespace
