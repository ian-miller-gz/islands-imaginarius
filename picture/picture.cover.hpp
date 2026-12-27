// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "picture.mask.hpp"

namespace PHOTO::PICTURE {

using Cells = std::array<Channel, SIDE * SIDE>;

using Shade = std::shared_ptr<const Cells>;

struct Cover {
  Size size;
  Channel rest = 0;
  std::shared_ptr<const Vector<Shade>> table;
};

auto whole() -> const Shade &;

auto shade(const Cells &cells) -> Shade;

auto shade(const Cover &cover, Whole tile) -> Shade;

auto coverage(const Cover &cover, Cell cell) -> Channel;

using Selection = std::shared_ptr<const Cover>;

struct Dab {
  Whole tile = 0;
  Shade laid;
};

auto with(const Cover &cover, const Vector<Dab> &dabs) -> Cover;

auto cover(const Mask &mask) -> Cover;

auto bits(const Cover &cover, Channel least = 128) -> Mask;

auto selection(Cover cover) -> Selection;
auto selection(const Mask &mask) -> Selection;

auto rows(const Cover &cover, Whole tile, Channel least = 128) -> Rows;

auto chosen(const Cover &cover, Cell cell) -> Flag;

auto count(const Cover &cover) -> Whole;

auto added(const Cover &one, const Cover &other) -> Cover;
auto both(const Cover &one, const Cover &other) -> Cover;
auto less(const Cover &one, const Cover &other) -> Cover;

auto rest(const Cover &cover) -> Cover;

auto shifted(const Cover &cover, Integer x, Integer y, Size size) -> Cover;

auto regathered(const Cover &cover, Cell from, Whole across, Whole tile)
  -> Shade;

auto box(const Cover &cover) -> Window;

auto lay(const Tile &under, const Shade &by, const Tile &colours, Flag erase)
  -> Tile;

auto alike(const Cover &one, const Cover &other) -> Flag;

}  // namespace PHOTO::PICTURE
