// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PHOTO::COMPOSITE {

auto own(
  const PICTURE::Picture &picture, const PICTURE::Layer &layer, Whole tile)
  -> PICTURE::Tile;

struct Run {
  Whole from = 0, count = PICTURE::LAYERS;
};

auto tile(const PICTURE::Picture &picture, Whole tile, const Run &run = {})
  -> PICTURE::Tile;

auto colour(const PICTURE::Picture &picture, PICTURE::Cell cell)
  -> PICTURE::Colour;

auto aimed(const PICTURE::Picture &picture, PICTURE::Cell cell)
  -> PICTURE::Colour;

auto under(const PICTURE::Picture &picture, PICTURE::Cell cell) -> Whole;

auto reader(PICTURE::Picture picture, Flag shown) -> PICTURE::SEARCH::Reader;

auto digest(const PICTURE::Picture &picture) -> Word;

}  // namespace PHOTO::COMPOSITE
