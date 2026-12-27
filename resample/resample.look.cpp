// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "resample.look.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RESAMPLE;
using PICTURE::SIDE;

constexpr Whole COUNT = SIDE * SIDE;
constexpr Float WIDEST = 640;

struct Reach {
  Float west = -BEYOND, north = -BEYOND, east = BEYOND, south = BEYOND;
  Float least = -BEYOND, most = 1;
};

auto reached(const Look &look, const Places &places) -> Reach {
  Reach made;
  for (Whole one = 0; one < ::COUNT; ++one) {
    if (look.part[one] <= 0) continue;
    made.west = std::min(made.west, places.x[one]);
    made.north = std::min(made.north, places.y[one]);
    made.east = std::max(made.east, places.x[one]);
    made.south = std::max(made.south, places.y[one]);
    const auto [less, more] = std::minmax(look.across[one], look.down[one]);
    made.least = std::min(made.least, std::max(less, more / Float(SPREAD)));
    made.most = std::max(made.most, more);
  }
  return made;
}

auto suited(const Reach &reach, Whole levels) -> Whole {
  Whole level = 0;
  Float half = 2;
  const Float wide =
    std::max(reach.east - reach.west, reach.south - reach.north);
  while (level + 1 < levels &&
         (reach.least >= half || wide * 2 / half > ::WIDEST)) {
    ++level;
    half *= 2;
  }
  return level;
}

auto still(const Look &look, const Places &places) -> Flag {
  const auto between = [](Float value) {
    return value - std::floor(value) != 0.5f;
  };
  for (Whole one = 0; one < ::COUNT; ++one)
    if (
      look.part[one] > 0 &&
      (look.across[one] != 1 || look.down[one] != 1 || look.part[one] < 1 ||
       between(places.x[one]) || between(places.y[one])))
      return false;
  return true;
}

}  // namespace

void PHOTO::RESAMPLE::look(
  Look &look, const Places &places, const PICTURE::Window &box, Whole levels) {
  look.box = box;
  measure(look, places, box);
  const Reach reach = ::reached(look, places);
  look.empty = reach.east < reach.west;
  if (look.empty) return;
  look.still = ::still(look, places);
  look.level = ::suited(reach, levels);
  const Float half = Float(Whole{1} << look.level);
  const Float wide = std::clamp(reach.most / half, 1.0f, Float(SPREAD));
  const Integer room = Integer(std::ceil(wide * 2)) + 2;
  const auto seat = [&](Float value) {
    return Integer(std::floor(value / half));
  };
  look.window = {
    {seat(reach.west) - room, seat(reach.north) - room},
    {seat(reach.east) + room + 1, seat(reach.south) + room + 1}};
}
