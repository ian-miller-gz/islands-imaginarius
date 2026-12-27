// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "bake.hpp"

namespace PHOTO::BAKE {

struct Block {
  PICTURE::Window window;
  Vector<Whole> tiles;
};

struct Work {
  PICTURE::Picture before;
  Want want;
  const RECIPE::Row *row = nullptr;
  RECIPE::Place place;
  RECIPE::Kernel kernel;
  RECIPE::Gather gather;
  Vector<Block> blocks;
  Vector<Vector<PICTURE::Patch>> made;
  std::shared_ptr<Work> outer;
  PICTURE::Cell from;
};

auto outer(const Work &work) -> std::shared_ptr<Work>;

auto spread(Work &outer, PICTURE::Picture picture) -> PICTURE::Picture;

auto blocks(const Work &work, const PICTURE::Window *view) -> Vector<Block>;

auto over(
  const Work &work, Whole tile, const PICTURE::Tile &under,
  const PICTURE::Tile &top, Flag atop) -> PICTURE::Tile;

auto faded(const Work &work, Whole tile) -> PICTURE::Tile;

auto empty(const PICTURE::Window &window, Whole level) -> RECIPE::Field;

auto tile(const RECIPE::Field &field, PICTURE::Cell corner) -> PICTURE::Tile;

auto spread(const Work &work, const Block &block) -> Vector<PICTURE::Patch>;

}  // namespace PHOTO::BAKE
