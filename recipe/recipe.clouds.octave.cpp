// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <cmath>

#include "recipe.chance.hpp"
#include "recipe.clouds.hpp"

namespace {
using namespace PHOTO;
using RECIPE::CLOUDS::Octave;

constexpr Float AXIS = 1.0f, SLANT = 0.70710678f;
constexpr std::array<std::array<Float, 2>, 8> WAYS = {
  {{AXIS, 0},
   {SLANT, SLANT},
   {0, AXIS},
   {-SLANT, SLANT},
   {-AXIS, 0},
   {-SLANT, -SLANT},
   {0, -AXIS},
   {SLANT, -SLANT}}};

struct Knot {
  Float slope = 0, rest = 0;
};

struct Column {
  Whole knot = 0;
  Float part = 0, eased = 0;
};

struct Line {
  Integer first = 0;
  Vector<Column> columns;
};

auto eased(Float t) -> Float {
  return t * t * t * (t * (t * 6.0f - 15.0f) + 10.0f);
}

auto way(const Octave &octave, Integer x, Integer y)
  -> const std::array<Float, 2> & {
  const auto held = [](Integer at, Integer many) {
    return std::uint32_t(many == 0 ? at : (at % many + many) % many);
  };
  const std::uint32_t drawn =
    RECIPE::hash(held(x, octave.wide), held(y, octave.deep), octave.seed);
  return ::WAYS[drawn % ::WAYS.size()];
}

auto line(const Octave &octave, Integer from, Integer to) -> Line {
  const Float first = std::floor((Float(from) + 0.5f) * octave.scale);
  Line made{Integer(first), {}};
  for (Integer x = from; x < to; ++x) {
    const Float at = (Float(x) + 0.5f) * octave.scale, west = std::floor(at);
    made.columns.push_back(
      {Whole(west - first), at - west, ::eased(at - west)});
  }
  return made;
}

auto knots(const Octave &octave, const Line &line, Integer y) -> Vector<Knot> {
  const Float at = (Float(y) + 0.5f) * octave.scale, north = std::floor(at);
  const Float part = at - north, lower = ::eased(part);
  Vector<Knot> made(line.columns.back().knot + 2);
  Integer x = line.first;
  for (Knot &one : made) {
    const auto &up = ::way(octave, x, Integer(north));
    const auto &down = ::way(octave, x, Integer(north) + 1);
    const Float rest = up[1] * part;
    one = {
      up[0] + (down[0] - up[0]) * lower,
      rest + (down[1] * (part - 1.0f) - rest) * lower};
    ++x;
  }
  return made;
}

}  // namespace

void PHOTO::RECIPE::CLOUDS::add(
  const Octave &octave, const PICTURE::Window &window, Vector<Float> &to) {
  const ::Line line = ::line(octave, window.from.x, window.to.x);
  if (line.columns.empty()) return;
  Float *next = to.data();
  for (Integer y = window.from.y; y < window.to.y; ++y) {
    const Vector<Knot> knots = ::knots(octave, line, y);
    for (const Column &one : line.columns) {
      const Knot &west = knots[one.knot], &east = knots[one.knot + 1];
      const Float left = west.slope * one.part + west.rest;
      const Float right = east.slope * (one.part - 1.0f) + east.rest;
      *next++ += (left + (right - left) * one.eased) * octave.height;
    }
  }
}
