// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "picture.stack.hpp"

namespace PHOTO::PICTURE {

auto alpha(const Tile &tile) -> Shade;

auto thinned(const Tile &tile, const Shade &mask, Channel density) -> Tile;

}  // namespace PHOTO::PICTURE

namespace PHOTO::PICTURE::STACK {

enum Veil { REVEAL, HIDE, CHOSEN, REST };

auto veils(const Picture &picture, Whole layer, Veil veil) -> Flag;

auto veiled(const Picture &picture, Whole layer, Veil veil) -> Edit;

auto applies(const Picture &picture, Whole layer) -> Flag;

struct Applied {
  Picture before;
  Whole layer = 0, next = 0;
  Vector<Patch> patches;
};

auto turn(Applied &applied, Whole tiles) -> Flag;

auto done(const Applied &applied) -> Edit;

}  // namespace PHOTO::PICTURE::STACK
