// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <cmath>

#include "resample.look.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RESAMPLE;
using PICTURE::SIDE;

auto holds(const PICTURE::Window &box, PICTURE::Cell cell) -> Flag {
  return cell.x >= box.from.x && cell.x < box.to.x && cell.y >= box.from.y &&
         cell.y < box.to.y;
}

template <class Take>
void passed(
  const Look &look, const Places &places, PICTURE::Size size,
  const Take &take) {
  for (Whole one = 0; one < look.part.size(); ++one) {
    const PICTURE::Cell cell{
      Integer(std::floor(places.x[one])), Integer(std::floor(places.y[one]))};
    const Whole tile = PICTURE::seat(size, cell);
    if (::holds(look.box, cell) && tile != NONE)
      take(one, tile, Whole(cell.y) % SIDE * SIDE + Whole(cell.x) % SIDE);
  }
}

}  // namespace

auto PHOTO::RESAMPLE::near(
  const PICTURE::Tiles &from, const Look &look, const Places &places)
  -> PICTURE::Tile {
  PICTURE::Pixels made{};
  ::passed(look, places, from.size, [&](Whole one, Whole tile, Whole at) {
    if (const PICTURE::Tile &held = PICTURE::at(from, tile))
      made[one] = (*held)[at];
  });
  return PICTURE::tile(made);
}

auto PHOTO::RESAMPLE::near(
  const PICTURE::Cover &from, const Look &look, const Places &places)
  -> PICTURE::Shade {
  PICTURE::Cells made;
  made.fill(from.rest);
  Whole last = NONE;
  PICTURE::Shade held;
  ::passed(look, places, from.size, [&](Whole one, Whole tile, Whole at) {
    if (tile != last) held = PICTURE::shade(from, last = tile);
    made[one] = held ? (*held)[at] : 0;
  });
  return PICTURE::shade(made);
}
