// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "tools.liquify.look.hpp"

namespace PHOTO::TOOLS::LIQUIFY {

struct Plane {
  PICTURE::Cell from;
  Whole step = 1;
  Whole w = 0, h = 0;
  Vector<Float> x, y, frozen;
};

void read(const Mesh &mesh, Plane &plane);

auto taken(const Plane &plane, Float x, Float y) -> VIEWPORT::Point;

struct Dab {
  VIEWPORT::Point at;
  VIEWPORT::Point by;
  Float turn = 0;
};

void lay(Mesh &mesh, const Tip &tip, const Dab &dab, const WORK::Share &share);

struct Drawn {
  std::array<Float, PICTURE::SIDE * PICTURE::SIDE> x{}, y{}, frozen{};
};

void draw(const Mesh &mesh, Whole level, PICTURE::Cell corner, Drawn &drawn);

auto drawn(
  const PICTURE::Picture &before, Whole tile, const Drawn &from, Flag veiled)
  -> PICTURE::Tile;

auto mark(const Mesh &mesh, Whole level, PICTURE::Cell corner)
  -> std::uint64_t;

}  // namespace PHOTO::TOOLS::LIQUIFY
