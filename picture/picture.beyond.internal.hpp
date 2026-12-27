// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "picture.beyond.hpp"

namespace PHOTO::PICTURE::BEYOND {

auto sized(const Window &window) -> Size;

enum Lies { WITHIN, ACROSS, OUTSIDE };
auto lies(Size size, Cell cell) -> Lies;

template <typename Told>
auto each(Cell cell, Told told) -> Shade {
  Cells made;
  for (Integer y = 0; y < Integer(SIDE); ++y)
    for (Integer x = 0; x < Integer(SIDE); ++x)
      made[Whole(y * Integer(SIDE) + x)] = told(Cell{cell.x + x, cell.y + y});
  return PICTURE::shade(made);
}

auto veiled(const Beyond &beyond, Size size) -> Flag;

auto known(const Layer &layer) -> Cover;

auto spread(const Cover &known, Cell from, const Window &window, Flag edged)
  -> Cover;

}  // namespace PHOTO::PICTURE::BEYOND
