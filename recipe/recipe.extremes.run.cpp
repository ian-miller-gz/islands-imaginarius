// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "recipe.extremes.hpp"

namespace {
using namespace PHOTO;
using RECIPE::EXTREMES::Which;

constexpr Whole SQUARE = 16;

struct Plane {
  Whole wide = 0, deep = 0;
  Vector<Float> cells;
};

template <Which WHICH>
void pick(const Float *one, const Float *other, Whole count, Float *to) {
  for (Whole at = 0; at < count; ++at) {
    const Flag first = WHICH == RECIPE::EXTREMES::MOST ? one[at] > other[at]
                                                       : one[at] < other[at];
    to[at] = first ? one[at] : other[at];
  }
}

template <Which WHICH>
auto running(const Plane &from, Whole segment, Flag forward) -> Vector<Float> {
  const Whole wide = from.wide;
  Vector<Float> made = from.cells;
  for (Whole step = 1; step < from.deep; ++step) {
    const Whole row = forward ? step : from.deep - 1 - step;
    if ((forward ? row : row + 1) % segment == 0) continue;
    Float *line = &made[row * wide];
    const Float *before = forward ? line - wide : line + wide;
    ::pick<WHICH>(line, before, wide, line);
  }
  return made;
}

auto turned(const Plane &from) -> Plane {
  Plane made{from.deep, from.wide, Vector<Float>(from.cells.size())};
  for (Whole top = 0; top < from.deep; top += SQUARE)
    for (Whole left = 0; left < from.wide; left += SQUARE) {
      const Whole foot = std::min(top + SQUARE, from.deep);
      const Whole right = std::min(left + SQUARE, from.wide);
      for (Whole x = left; x < right; ++x)
        for (Whole y = top; y < foot; ++y)
          made.cells[x * made.wide + y] = from.cells[y * from.wide + x];
    }
  return made;
}

template <Which WHICH>
auto swept(const Plane &from, Whole radius) -> Plane {
  const Whole segment = 2 * radius + 1, wide = from.wide;
  const Vector<Float> ahead = ::running<WHICH>(from, segment, true);
  const Vector<Float> back = ::running<WHICH>(from, segment, false);
  Plane made{wide, from.deep - 2 * radius, {}};
  made.cells.resize(made.wide * made.deep);
  for (Whole row = 0; row < made.deep; ++row)
    ::pick<WHICH>(
      &back[row * wide], &ahead[(row + 2 * radius) * wide], wide,
      &made.cells[row * wide]);
  return ::turned(made);
}

}  // namespace

void PHOTO::RECIPE::EXTREMES::laid(
  const Field &from, Whole radius, Which which, Field &to) {
  const PICTURE::Window &window = from.window;
  Plane plane;
  plane.wide = Whole(window.to.x - window.from.x);
  plane.deep = Whole(window.to.y - window.from.y);
  const auto act = which == MOST ? ::swept<MOST> : ::swept<LEAST>;
  for (const auto channel :
       {&Field::red, &Field::green, &Field::blue, &Field::alpha}) {
    plane.cells = from.*channel;
    to.*channel = act(act(plane, radius), radius).cells;
  }
}
