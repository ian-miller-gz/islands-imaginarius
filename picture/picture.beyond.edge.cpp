// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <memory>

#include "picture.beyond.internal.hpp"
#include "picture.cover.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr Integer STEP = SIDE;

auto nearest(Size size, Cell cell) -> Cell {
  return {
    std::clamp<Integer>(cell.x, 0, Integer(size.w) - 1),
    std::clamp<Integer>(cell.y, 0, Integer(size.h) - 1)};
}

auto edged(const Cover &known, Cell cell) -> Shade {
  const Cell from = ::nearest(known.size, cell);
  Cell to = ::nearest(known.size, {cell.x + ::STEP - 1, cell.y + ::STEP - 1});
  const Vector<Whole> read = met(known.size, {from, {++to.x, ++to.y}});
  const Shade first = shade(known, read.front());
  const Flag even =
    (!first || first == whole()) && std::ranges::all_of(read, [&](Whole tile) {
      return shade(known, tile) == first;
    });
  if (even) return first;
  return BEYOND::each(cell, [&](Cell one) {
    return coverage(known, ::nearest(known.size, one));
  });
}

}  // namespace

auto PHOTO::PICTURE::BEYOND::spread(
  const Cover &known, Cell from, const Window &window, Flag edged) -> Cover {
  const Size size = sized(window);
  const Cell apart{window.from.x - from.x, window.from.y - from.y};
  return covered(size, known.rest, [&](Whole tile) {
    return BEYOND::shade(known, apart, across(size), tile, edged);
  });
}

auto PHOTO::PICTURE::BEYOND::shade(
  const Cover &known, Cell from, Whole across, Whole tile, Flag edged)
  -> Shade {
  const Cell at = corner({across * SIDE, SIDE}, tile);
  const Cell cell{at.x + from.x, at.y + from.y};
  return edged && BEYOND::lies(known.size, cell) != WITHIN
           ? ::edged(known, cell)
           : regathered(known, from, across, tile);
}
