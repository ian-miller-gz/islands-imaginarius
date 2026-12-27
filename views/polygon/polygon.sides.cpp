// SPDX-License-Identifier: AGPL-3.0-or-later
#include "polygon.sides.hpp"

#include <cmath>

namespace {
using namespace PHOTO;
using PICTURE::Cell;
using PICTURE::Spot;

constexpr double STEEP = 0.41421356237309503;

auto celled(Spot at) -> Cell {
  return {Integer(std::floor(at.x)), Integer(std::floor(at.y))};
}

}  // namespace

auto PHOTO::VIEWS::POLYGON::crossing(Spot at) -> Spot {
  return {std::round(at.x), std::round(at.y)};
}

auto PHOTO::VIEWS::POLYGON::straight(Spot from, Spot to) -> Spot {
  const double x = to.x - from.x, y = to.y - from.y;
  const double across = std::abs(x), down = std::abs(y);
  if (down <= across * ::STEEP) return {to.x, from.y};
  if (across <= down * ::STEEP) return {from.x, to.y};
  const double both = std::round((across + down) / 2);
  return {from.x + std::copysign(both, x), from.y + std::copysign(both, y)};
}

auto PHOTO::VIEWS::POLYGON::sides(
  const Vector<Spot> &corners, PICTURE::Size size) -> PICTURE::Mask {
  PICTURE::Mask mask{size, {}};
  TOOLS::SELECT::Path path;
  Vector<PICTURE::Run> runs;
  Vector<Whole> touched;
  for (const Spot &corner : corners)
    static_cast<void>(TOOLS::SELECT::along(path, ::celled(corner)));
  for (const Cell &cell : path.cells) runs.push_back({cell, 1});
  PICTURE::put(mask, runs, {}, touched);
  return mask;
}
