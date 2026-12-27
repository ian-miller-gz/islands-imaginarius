// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>

#include "tools.fill.hpp"

namespace PHOTO::TOOLS::FILL {

struct Around {
  static constexpr Whole NEAR = 9;
  PICTURE::Size size;
  const PICTURE::SEARCH::Reader &read;
  PICTURE::Colour pressed;
  Whole tile = 0;
  std::array<PICTURE::Tile, NEAR> tiles = {};
  std::array<Flag, NEAR> known = {};

  auto at(Integer x, Integer y) -> Float;
};

auto solid(const PICTURE::Rows &rows) -> PICTURE::Shade;

}  // namespace PHOTO::TOOLS::FILL
