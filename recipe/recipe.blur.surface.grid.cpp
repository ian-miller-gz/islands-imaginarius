// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "recipe.blur.surface.grid.hpp"

#include <algorithm>

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE::SURFACE;
using RECIPE::BLUR::Plane;

auto side(Float radius) -> Integer {
  return std::max<Integer>(Integer(radius / 4.0f), 1);
}

auto rest(Float radius, Integer side) -> Float {
  return ((2.0f * radius + 1.0f) / Float(side) - 1.0f) / 2.0f;
}

auto cells(const PICTURE::Window &window, const Reach &reach)
  -> PICTURE::Window {
  const Integer side = ::side(reach.radius);
  const Integer more = Integer(::rest(reach.radius, side)) + 1;
  const auto low = [&](Integer at) { return celled(at, side).first - more; };
  const auto [from, to] = window;
  const Integer over = 2 * more + 2;
  return {
    {low(from.x), low(from.y)}, {low(to.x - 1) + over, low(to.y - 1) + over}};
}

struct Splat {
  const Source &from;
  Grid &grid;

  void pixel(Whole at, Whole cell) const {
    const Float level = from.levels[at], place = std::max(level, 0.0f) / DEEP;
    const Whole step = std::min(Whole(place), STEPS - 2);
    const Float far = from.alpha[at] * (place - Float(step));
    const Float near = from.alpha[at] - far;
    grid.weight[step].cells[cell] += near;
    grid.weight[step + 1].cells[cell] += far;
    grid.level[step].cells[cell] += near * level;
    grid.level[step + 1].cells[cell] += far * level;
  }

  void row(Integer y, Whole cell) const {
    const auto &[first, last] = from.window;
    const Integer side = grid.side, left = grid.cells.from.x * side - first.x;
    const Integer wide = (grid.cells.to.x - grid.cells.from.x) * side;
    const Integer at = (y - first.y) * (last.x - first.x) + left;
    for (Integer x = 0; x < wide; ++x)
      pixel(Whole(at + x), cell + Whole(x / side));
  }
};

void spread(Vector<Plane> &planes, Float width) {
  const Vector<Plane> from = planes;
  for (Whole step = 0; step < STEPS; ++step)
    for (Whole other = 0; other < STEPS; ++other) {
      if (other == step) continue;
      const Whole apart = other > step ? other - step : step - other;
      const Float weight = 1.0f - Float(apart) * DEEP / width;
      if (weight <= 0.0f) continue;
      const Float *source = from[other].cells.data();
      Float *to = planes[step].cells.data();
      const Whole count = from[other].cells.size();
      for (Whole at = 0; at < count; ++at) to[at] += weight * source[at];
    }
}

}  // namespace

auto PHOTO::RECIPE::SURFACE::need(
  const PICTURE::Window &window, const Reach &reach) -> PICTURE::Window {
  const auto [from, to] = ::cells(window, reach);
  const Integer side = ::side(reach.radius);
  return {{from.x * side, from.y * side}, {to.x * side, to.y * side}};
}

auto PHOTO::RECIPE::SURFACE::grid(
  const Source &from, const Reach &reach, const PICTURE::Window &window)
  -> Grid {
  Grid made{::cells(window, reach), ::side(reach.radius), {}, {}};
  const auto [first, last] = made.cells;
  const Whole w = Whole(last.x - first.x), h = Whole(last.y - first.y);
  made.weight.assign(STEPS, Plane{w, h, Vector<Float>(w * h)});
  made.level = made.weight;
  const ::Splat splat{from, made};
  for (Integer y = 0; y < Integer(h) * made.side; ++y)
    splat.row(first.y * made.side + y, w * Whole(y / made.side));
  for (auto *planes : {&made.weight, &made.level}) {
    for (Plane &plane : *planes)
      BLUR::box(plane, ::rest(reach.radius, made.side));
    ::spread(*planes, reach.width);
  }
  return made;
}
