// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "recipe.blur.surface.grid.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE::SURFACE;

struct Corner {
  Whole cell = 0;
  Float part = 0;
};

auto corners(const Grid &grid, const Cell &x, const Cell &y)
  -> std::array<Corner, 4> {
  const auto [first, last] = grid.cells;
  const Whole wide = Whole(last.x - first.x);
  const Whole at = Whole(y.first - first.y) * wide + Whole(x.first - first.x);
  return {
    {{at, (1 - x.part) * (1 - y.part)},
     {at + 1, x.part * (1 - y.part)},
     {at + wide, (1 - x.part) * y.part},
     {at + wide + 1, x.part * y.part}}};
}

}  // namespace

auto PHOTO::RECIPE::SURFACE::celled(Integer pixel, Integer side) -> Cell {
  const Float at = (Float(pixel) + 0.5f) / Float(side) - 0.5f;
  const Float low = std::floor(at);
  return {Integer(low), at - low};
}

auto PHOTO::RECIPE::SURFACE::read(
  const Grid &grid, const Cell &x, const Cell &y, Float level) -> Float {
  const Float place = std::max(level, 0.0f) / DEEP;
  const Whole step = std::min(Whole(place), STEPS - 2);
  const Float far = place - Float(step), near = 1.0f - far;
  Float weight = 0, sum = 0;
  for (const auto &[cell, part] : ::corners(grid, x, y)) {
    weight += part * (near * grid.weight[step].cells[cell] +
                      far * grid.weight[step + 1].cells[cell]);
    sum += part * (near * grid.level[step].cells[cell] +
                   far * grid.level[step + 1].cells[cell]);
  }
  return sum / std::max(weight, 1e-12f);
}

auto PHOTO::RECIPE::SURFACE::gridded(
  const Source &from, const Reach &reach, const PICTURE::Window &window)
  -> Vector<Float> {
  const Grid grid = SURFACE::grid(from, reach, window);
  const auto &[first, last] = from.window;
  Vector<Float> made;
  for (Integer y = window.from.y; y < window.to.y; ++y) {
    const Cell down = celled(y, grid.side);
    const Whole row = Whole(y - first.y) * Whole(last.x - first.x);
    for (Integer x = window.from.x; x < window.to.x; ++x) {
      const Float level = from.levels[row + Whole(x - first.x)];
      made.push_back(read(grid, celled(x, grid.side), down, level));
    }
  }
  return made;
}
