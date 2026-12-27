// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../cartridge.hpp"
#include "composite.stack.internal.hpp"

using namespace PHOTO::PICTURE;

auto PHOTO::COMPOSITE::own(
  const Picture &picture, const Layer &layer, Whole tile) -> Tile {
  const Tile &held = at(layer.tiles, tile);
  if (!picture.piece || picture.piece->layer != layer.number) return held;
  return PIECE::laid(held, *picture.piece, picture.size, tile);
}

auto PHOTO::COMPOSITE::program(
  const Picture &picture, Whole tile, const Run &run, const Aid &aid)
  -> Program {
  WALK::Walk walk{
    .picture = picture,
    .tile = tile,
    .run = run,
    .aid = aid,
    .made = {{}, NONE}};
  WALK::members(walk, 0, picture.layers.size(), 0);
  walk.made.mark = std::min(walk.made.mark, walk.made.sheets.size());
  return std::move(walk.made);
}

auto PHOTO::COMPOSITE::stack(const Picture &picture, Whole tile, const Run &run)
  -> Stack {
  return program(picture, tile, run).sheets;
}
