// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "composite.effects.hpp"

namespace PHOTO::COMPOSITE {

struct Program {
  Stack sheets;
  Whole mark = 0;
};

struct Aid {
  EFFECTS::Memory *memory = nullptr;
  Flag bare = false;
};

auto program(
  const PICTURE::Picture &picture, Whole tile, const Run &run = {},
  const Aid &aid = {}) -> Program;

auto lowest(const Stack &stack) -> Whole;

auto plain(const Sheet &sheet) -> Flag;

auto stored(const Buffer &buffer) -> PICTURE::Tile;

}  // namespace PHOTO::COMPOSITE
