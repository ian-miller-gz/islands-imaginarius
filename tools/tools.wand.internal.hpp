// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>

#include "tools.wand.hpp"

namespace PHOTO::TOOLS::WAND {

auto reader(const PICTURE::Picture &picture, Flag shown)
  -> PICTURE::SEARCH::Reader;

auto edged(
  const PICTURE::Mask &mask, const Choice &choice, const WORK::Share &share)
  -> PICTURE::Cover;

constexpr Whole BINS = 64;

struct Colours {
  Vector<PICTURE::Row> bins = Vector<PICTURE::Row>(BINS * BINS);
  Flag clear = false;
  Flag any = false, one = true;
  PICTURE::Colour first;
};

void add(
  Colours &colours, const PICTURE::Tile &tile, const PICTURE::Rows &rows);

void add(Colours &colours, const Colours &other);

void widen(Colours &colours, Whole by);

auto matches(const Colours &colours, const PICTURE::Tile &tile)
  -> PICTURE::Rows;

}  // namespace PHOTO::TOOLS::WAND
