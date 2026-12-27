// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>

#include "../composite.hpp"

namespace PHOTO::TOOLS {

enum Manner {
  OVER,
  BEHIND,
  ERASE,
  REPLACE
};

using Source =
  std::function<PICTURE::Tile(Whole tile, const PICTURE::Tile &before)>;

struct Paint {
  Source source;
  Manner manner = OVER;
  PICTURE::Blend blend = PICTURE::NORMAL;
  PICTURE::Channel opacity = PALETTE::WHOLE;
};

auto plain(PICTURE::Colour colour) -> Source;

auto full(const PICTURE::Picture &before, const Paint &paint, Whole tile)
  -> PICTURE::Tile;

auto thinned(
  const Paint &paint, const PICTURE::Shade &cover, PICTURE::Cell corner)
  -> PICTURE::Shade;

auto painted(
  const PICTURE::Picture &before, const Paint &paint, Whole tile,
  const PICTURE::Shade &cover) -> PICTURE::Tile;

}  // namespace PHOTO::TOOLS
