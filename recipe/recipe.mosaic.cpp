// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <bit>

#include "recipe.mosaic.hpp"
#include "recipe.reader.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE::MOSAIC;
using RECIPE::Field;

constexpr Whole FINE = 2, HALVINGS = 6;

auto mean(const Float *from, Whole stride, const Run &wide, const Run &deep)
  -> Float {
  Float sum = 0;
  for (Whole row = 0; row < deep.parts.size(); ++row, from += stride) {
    Float one = 0;
    for (Whole at = 0; at < wide.parts.size(); ++at)
      one += from[at] * wide.parts[at];
    sum += one * deep.parts[row];
  }
  return sum;
}

void lay(
  const Vector<Float> &from, const Line &wide, const Line &deep,
  Vector<Float> &to) {
  const Whole stride = Whole(wide.to - wide.from);
  Float *next = to.data();
  Vector<Float> cells(wide.runs.size());
  for (Whole y = 0; y < deep.places.size(); ++y) {
    const Run &rows = deep.runs[deep.places[y]];
    const Float *row = from.data() + Whole(rows.first - deep.from) * stride;
    if (y == 0 || deep.places[y] != deep.places[y - 1])
      for (Whole at = 0; at < cells.size(); ++at)
        cells[at] = ::mean(
          row + (wide.runs[at].first - wide.from), stride, wide.runs[at], rows);
    for (const Whole place : wide.places) *next++ = cells[place];
  }
}

auto coarser(double side) -> Whole {
  const Whole halvings = std::bit_width(Whole(side)) - 1;
  return std::clamp(halvings, FINE, FINE + HALVINGS) - FINE;
}

void laid(RECIPE::Reader &from, const Axis &wide, const Axis &deep, Field &to) {
  const Whole coarse = ::coarser(wide.side);
  const double step = double(Whole{1} << coarse);
  const PICTURE::Window &window = to.window;
  const Line across = line(wide, window.from.x, window.to.x, step);
  const Line down = line(deep, window.from.y, window.to.y, step);
  Field given;
  RECIPE::read(
    from, coarse, {{across.from, down.from}, {across.to, down.to}}, given);
  ::lay(given.red, across, down, to.red);
  ::lay(given.green, across, down, to.green);
  ::lay(given.blue, across, down, to.blue);
  ::lay(given.alpha, across, down, to.alpha);
}

auto gather(const PICTURE::Recipe &recipe, const RECIPE::Place &place)
  -> RECIPE::Gather {
  const double side =
    double(RECIPE::told(recipe, "cell")) / double(Whole{1} << place.level);
  const Axis wide{double(place.bounds.from.x), side, double(place.size.w)};
  const Axis deep{double(place.bounds.from.y), side, double(place.size.h)};
  return [=](RECIPE::Reader &from, Field &to) {
    if (side < 1.0)
      RECIPE::read(from, 0, to.window, to);
    else
      ::laid(from, wide, deep, to);
  };
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "mosaic",
      .title = "mosaic.title",
      .fields = {{.id = "cell", .least = 2, .most = 200, .resting = 10}}},
   .use = RECIPE::SPREAD,
   .menu = "filter.pixelate",
   .rank = 10,
   .gather = ::gather});

}  // namespace
