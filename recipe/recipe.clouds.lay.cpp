// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "recipe.clouds.hpp"

namespace {
using namespace PHOTO;
using RECIPE::CLOUDS::Octave;

constexpr Integer PERIOD = 256;
constexpr Whole OCTAVES = 8;
constexpr Float CONTRAST = 0.7f, MIDDLE = 0.5f;

auto octaves(const RECIPE::Place &place, Whole seed) -> Vector<Octave> {
  const Integer wide = Integer(place.size.w) << place.level;
  const Integer deep = Integer(place.size.h) << place.level;
  const Flag joined = wide % ::PERIOD == 0 && deep % ::PERIOD == 0;
  Vector<Octave> made;
  for (Whole at = 0; at + place.level < ::OCTAVES; ++at) {
    const Integer finer = Integer{1} << at;
    made.push_back(
      {.scale = Float(finer << place.level) / Float(::PERIOD),
       .height = 1.0f / Float(finer),
       .wide = joined ? wide / ::PERIOD * finer : 0,
       .deep = joined ? deep / ::PERIOD * finer : 0,
       .seed = std::uint32_t(seed + at)});
  }
  return made;
}

}  // namespace

auto PHOTO::RECIPE::CLOUDS::laid(
  const PICTURE::Window &window, const Place &place, Whole seed)
  -> Vector<Float> {
  const Integer wide = window.to.x - window.from.x;
  const Integer deep = window.to.y - window.from.y;
  Vector<Float> made(Whole(wide * deep), 0.0f);
  for (const Octave &octave : ::octaves(place, seed)) add(octave, window, made);
  for (Float &one : made)
    one = std::clamp(::MIDDLE + ::CONTRAST * one, 0.0f, 1.0f);
  return made;
}
