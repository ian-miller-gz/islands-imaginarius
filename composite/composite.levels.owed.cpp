// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "../cartridge.hpp"
#include "composite.levels.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using COMPOSITE::Half;

struct Marks {
  Size size;
  Vector<Flag> tiles;
};

void mark(Marks &marks, Whole tile) {
  if (marks.tiles.empty())
    marks.tiles.resize(tiles(COMPOSITE::halved(marks.size, 1)));
  const Whole wide = across(marks.size);
  marks.tiles[tile / wide / 2 * ((wide + 1) / 2) + tile % wide / 2] = true;
}

void differ(Marks &marks, const Tiles &one, const Tiles &other) {
  if (one.table == other.table) return;
  for (Whole tile = 0; tile < tiles(marks.size); ++tile)
    if (at(one, tile) != at(other, tile)) ::mark(marks, tile);
}

void differ(Marks &marks, const Selection &one, const Selection &other) {
  if (one == other || !other) return;
  const Flag held = one && one->size == marks.size;
  for (Whole tile = 0; tile < tiles(marks.size); ++tile)
    if (!held || shade(*one, tile) != shade(*other, tile)) ::mark(marks, tile);
}

void covered(Marks &marks, const Picture &picture, Whole layer) {
  if (!picture.piece || picture.piece->layer != layer) return;
  if (picture.size != marks.size) return;
  for (const Whole tile : PIECE::reached(*picture.piece, picture.size))
    ::mark(marks, tile);
}

void filed(Vector<Half> &halves, const Marks &marks, Whole layer, Flag mask) {
  for (Whole tile = 0; tile < marks.tiles.size(); ++tile)
    if (marks.tiles[tile])
      halves.push_back({.layer = layer, .mask = mask, .tile = tile});
}

}  // namespace

auto PHOTO::COMPOSITE::kin(const Picture &picture, Whole number, Size size)
  -> Layer {
  const Whole found = place(picture, number);
  if (found != NONE && picture.size == size) return picture.layers[found];
  return {.number = number, .tiles = {size, nullptr}};
}

auto PHOTO::COMPOSITE::halves(const Picture &before, const Picture &now)
  -> Vector<Half> {
  Vector<Half> halves;
  for (Whole at = 0; at < now.layers.size(); ++at) {
    const Layer &layer = now.layers[at];
    const Layer old = kin(before, layer.number, now.size);
    Marks pixels{now.size, {}}, mask{now.size, {}};
    ::differ(pixels, old.tiles, layer.tiles);
    if (before.piece != now.piece) {
      ::covered(pixels, before, layer.number);
      ::covered(pixels, now, layer.number);
    }
    ::differ(mask, old.mask, layer.mask);
    ::filed(halves, pixels, at, false);
    ::filed(halves, mask, at, true);
  }
  Marks chosen{now.size, {}};
  ::differ(chosen, before.selection, now.selection);
  ::filed(halves, chosen, NONE, false);
  return halves;
}
