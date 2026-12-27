// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "resample.block.hpp"

namespace PHOTO::RESAMPLE {

using Values = std::array<Float, PICTURE::SIDE * PICTURE::SIDE>;

struct Look {
  Values across, down;
  Values part;
  Whole level = 0;
  PICTURE::Window window;
  PICTURE::Window box;
  Flag empty = true;
  Flag still = false;
};

void look(
  Look &look, const Places &places, const PICTURE::Window &box, Whole levels);

void measure(Look &look, const Places &places, const PICTURE::Window &box);

auto within(const PICTURE::Window &window, PICTURE::Size size, Whole level)
  -> PICTURE::Window;

void sample(
  const Block &block, const Look &look, const Places &places, Reading reading,
  Dots &made);

auto near(const PICTURE::Tiles &from, const Look &look, const Places &places)
  -> PICTURE::Tile;
auto near(const PICTURE::Cover &from, const Look &look, const Places &places)
  -> PICTURE::Shade;

}  // namespace PHOTO::RESAMPLE
