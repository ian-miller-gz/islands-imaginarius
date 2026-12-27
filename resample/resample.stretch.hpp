// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "resample.block.hpp"
#include "resample.size.hpp"

namespace PHOTO::RESAMPLE {

struct Stretch {
  PICTURE::Size to;
  Whole level = 0;
  double across = 1, down = 1;
  Reading reading = PICTURE::BICUBIC;
};

auto stretch(
  PICTURE::Size from, PICTURE::Size to, Reading reading, Whole levels)
  -> Stretch;

using Gather = std::function<Flag(Block &block, const PICTURE::Window &window)>;

auto stretched(
  Block &block, const Stretch &stretch, Whole tile, Dots &made,
  const Gather &gather) -> Flag;

}  // namespace PHOTO::RESAMPLE
