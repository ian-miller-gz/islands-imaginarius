// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "tools.select.hpp"

namespace {
using namespace PHOTO;
using PICTURE::Cell;
constexpr double STEP = 0.5;
}  // namespace

auto PHOTO::TOOLS::SELECT::box(const Path &path) -> Box {
  if (path.cells.empty()) return {};
  const auto [west, east] = std::ranges::minmax(path.cells, {}, &Cell::x);
  const auto [north, south] = std::ranges::minmax(path.cells, {}, &Cell::y);
  return {
    west.x, north.y, Whole(east.x - west.x) + 1, Whole(south.y - north.y) + 1};
}

auto PHOTO::TOOLS::SELECT::along(Path &path, Cell to) -> Whole {
  Vector<Cell> &cells = path.cells;
  const Whole before = cells.size();
  if (cells.empty())
    cells.push_back(to);
  else if (cells.back() != to) {
    const Vector<Cell> line = PICTURE::line(cells.back(), to);
    cells.insert(cells.end(), line.begin() + 1, line.end());
  }
  return cells.size() - before;
}

auto PHOTO::TOOLS::SELECT::closed(const Path &path) -> Vector<Cell> {
  Vector<Cell> cells = path.cells;
  if (cells.empty()) return cells;
  const Vector<Cell> line = PICTURE::line(cells.back(), cells.front());
  cells.insert(cells.end(), line.begin(), line.end());
  return cells;
}

auto PHOTO::TOOLS::SELECT::traced(const Path &path, PICTURE::Size size)
  -> PICTURE::Mask {
  PICTURE::Mask mask{size, {}};
  Vector<PICTURE::Run> runs;
  Vector<Whole> touched;
  for (const Cell &cell : closed(path)) runs.push_back({cell, 1});
  PICTURE::put(mask, runs, {}, touched);
  return mask;
}

void PHOTO::TOOLS::SELECT::went(Path &path, PICTURE::Spot to) {
  static_cast<void>(
    along(path, {Integer(std::floor(to.x)), Integer(std::floor(to.y))}));
  Vector<PICTURE::Spot> &spots = path.spots;
  if (
    !spots.empty() &&
    std::hypot(to.x - spots.back().x, to.y - spots.back().y) < ::STEP)
    return;
  spots.push_back(to);
}

void PHOTO::TOOLS::SELECT::carry(Path &path, Cell by) {
  for (Cell &cell : path.cells) cell = {cell.x + by.x, cell.y + by.y};
  for (PICTURE::Spot &spot : path.spots)
    spot = {spot.x + double(by.x), spot.y + double(by.y)};
}
