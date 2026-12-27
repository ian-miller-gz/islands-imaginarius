// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "composite.effects.hpp"

namespace PHOTO::COMPOSITE {

struct Kept {
  Stack sheets;
  Buffers below;
  EFFECTS::Memory effects;
};

struct Flat {
  Map<Whole, Kept> tiles;
};

void ready(Flat &flat, const Vector<Whole> &tiles);

auto quick(Flat &flat, const PICTURE::Picture &picture, Whole tile)
  -> PICTURE::Tile;

}  // namespace PHOTO::COMPOSITE
