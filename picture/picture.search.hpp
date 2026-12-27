// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include "picture.cover.hpp"
#include "picture.flood.hpp"

namespace PHOTO::PICTURE::SEARCH {

struct Choice {
  Whole tolerance = 0;
  Flag every = false;
  Flag corners = false;
};

using Reader = std::function<Tile(Whole tile)>;

using Share =
  std::function<Flag(Whole parts, const std::function<Flag(Whole part)> &part)>;

struct Work {
  Size size;
  Reader reader;
  Cell at;
  Choice choice;
  Selection wall;
  Flag begun = false;
  Colour pressed;
  std::optional<Colour> sought;
  Map<Whole, Rows> open;
  FLOOD::Flood flood;
  Whole next = 0;
};

auto begin(
  Size size, Reader reader, Cell at, const Choice &choice, Selection wall,
  std::optional<Colour> sought = {}) -> Work;

auto turn(Work &work, Whole tiles) -> Flag;

auto turn(Work &work, Whole tiles, const Share &share) -> Flag;

auto matches(const Tile &tile, Colour sought, Whole tolerance) -> Rows;

auto done(Work &work) -> Mask;

}  // namespace PHOTO::PICTURE::SEARCH
