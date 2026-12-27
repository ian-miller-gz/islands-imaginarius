// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "tools.edging.hpp"

namespace PHOTO::TOOLS::EDGING {

struct Reach {
  Float out = 0, in = 0;
};
auto reach(const Look &look) -> Reach;

struct Block {
  PICTURE::Window window;
  Vector<Whole> tiles;
};

auto blocks(const PICTURE::Cover &shape, const Reach &reach) -> Vector<Block>;

auto rim(Float reach) -> Whole;

auto covers(
  const PICTURE::Cover &shape, const Block &block, const Reach &reach, Flag cut)
  -> Vector<PICTURE::Shade>;

}  // namespace PHOTO::TOOLS::EDGING
