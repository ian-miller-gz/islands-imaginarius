// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <cmath>
#include <numbers>

#include "recipe.blur.hpp"
#include "recipe.lines.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE::LINES;

auto level(const Spot &way, double length) -> Way {
  const double slope = way.y / way.x, half = length / 2 * std::fabs(way.x);
  return {
    .path = [=](const Spot &pixel) -> Path {
      return {
        length, 0, pixel.y - pixel.x * slope, pixel.x - half, pixel.x + half};
    },
    .stem = [=](Whole, Integer place) -> Stem {
      return {{double(place), double(place) * slope}, {0, 1}};
    }};
}

auto steep(const Spot &way, double length) -> Way {
  const double slope = way.x / way.y, half = length / 2 * std::fabs(way.y);
  return {
    .path = [=](const Spot &pixel) -> Path {
      return {
        length, 0, pixel.x - pixel.y * slope, pixel.y - half, pixel.y + half};
    },
    .stem = [=](Whole, Integer place) -> Stem {
      return {{double(place) * slope, double(place)}, {1, 0}};
    }};
}

auto gather(const PICTURE::Recipe &recipe, const RECIPE::Place &place)
  -> RECIPE::Gather {
  const double angle =
    double(RECIPE::told(recipe, "angle")) * std::numbers::pi / 180.0;
  const double length =
    double(RECIPE::BLUR::shrunk(RECIPE::told(recipe, "distance"), place.level));
  const Spot way{std::cos(angle), -std::sin(angle)};
  Way made = std::fabs(way.x) >= std::fabs(way.y) ? ::level(way, length)
                                                  : ::steep(way, length);
  made.step = [=](double share) -> Step {
    return {1, 0, {way.x * length * share, way.y * length * share}};
  };
  return [made](RECIPE::Reader &from, RECIPE::Field &to) {
    averaged(from, made, to);
  };
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "blur.motion",
      .title = "blur.motion.title",
      .fields =
        {{.id = "angle", .least = -180, .most = 180, .resting = 0},
         {.id = "distance",
          .least = 1,
          .most = 2000,
          .resting = 10,
          .bend = 3}}},
   .use = RECIPE::SPREAD,
   .menu = "filter.blur",
   .rank = 30,
   .gather = ::gather});

}  // namespace
