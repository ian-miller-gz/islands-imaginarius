// SPDX-License-Identifier: AGPL-3.0-or-later
#include "viewport.grid.hpp"

#include <algorithm>

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWPORT;

auto wide(Whole side, Float scale) -> Flag {
  return Float(side) * scale >= Float(GRID::LEAST);
}

auto counted(Whole length, Whole side, Whole first) -> Whole {
  const Whole from = first == 0 ? side : first;
  return from < length ? (length - 1 - from) / side + 1 : 0;
}

}  // namespace

auto PHOTO::VIEWPORT::GRID::pixels(Float scale) -> Flag {
  return ::wide(1, scale);
}

auto PHOTO::VIEWPORT::GRID::cells(const PICTURE::Lattice &cell, Float scale)
  -> Flag {
  return ::wide(cell.w, scale) && ::wide(cell.h, scale);
}

auto PHOTO::VIEWPORT::GRID::lines(Size picture, const PICTURE::Lattice &cell)
  -> Count {
  const auto [w, h, x, y] = held(cell);
  return {::counted(picture.w, w, x), ::counted(picture.h, h, y)};
}

auto PHOTO::VIEWPORT::GRID::held(PICTURE::Lattice cell) -> PICTURE::Lattice {
  const Whole w = std::clamp(cell.w, Whole{1}, PICTURE::MOST);
  const Whole h = std::clamp(cell.h, Whole{1}, PICTURE::MOST);
  return {w, h, cell.x % w, cell.y % h};
}
