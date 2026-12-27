// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>
#include <limits>

#include "tools.heal.grid.hpp"
#include "tools.heal.hpp"
#include "tools.heal.plate.hpp"

namespace PHOTO::TOOLS::HEAL {

struct Ground {
  PICTURE::SEARCH::Reader reader;
  PICTURE::Size size;
  Vector<PICTURE::Tile> tiles;
  Vector<PICTURE::Channel> read;
};

auto ground(PICTURE::SEARCH::Reader reader, PICTURE::Size size) -> Ground;

auto read(Ground &ground, Vector<Whole> tiles, const WORK::Share &share)
  -> Flag;

auto colour(const Ground &ground, PICTURE::Cell cell) -> PICTURE::Colour;

using Values = std::array<Vector<Float>, 3>;

struct Work {
  PICTURE::Picture picture;
  PICTURE::Cover cover;
  Ground own;
  std::optional<Ground> other;
  std::optional<PICTURE::Cell> by;
  Plate plate;
  PICTURE::Cell from;
  Float size = 0;
  enum Step { SEEK, GATHER, SETTLE, LAY, MADE } step = SEEK;
  PICTURE::Cell corner;
  Vector<Grid> grids;
  Values values;
  PICTURE::Picture after;
};

auto given(const Work &work, PICTURE::Cell cell) -> PICTURE::Colour;

auto find(Work &work, const WORK::Share &share) -> Flag;

void trim(const Work &work, Grid &grid);

auto gather(Work &work, const WORK::Share &share) -> Flag;
auto settle(Work &work, const WORK::Share &share) -> Flag;
auto lay(Work &work, const WORK::Share &share) -> Flag;

inline auto moved(PICTURE::Cell cell, PICTURE::Cell by) -> PICTURE::Cell {
  return {cell.x + by.x, cell.y + by.y};
}

}  // namespace PHOTO::TOOLS::HEAL
