// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "resample.read.hpp"

namespace PHOTO::RESAMPLE {

using Dot [[gnu::vector_size(16)]] = Float;

struct Block {
  PICTURE::Window window;
  Whole wide = 0;
  Vector<Dot> dots;
  auto at(Integer x, Integer y) const -> const Dot * {
    return dots.data() + Whole(y - window.from.y) * wide +
           Whole(x - window.from.x);
  }
};

auto row(
  const PICTURE::Tiles &from, Integer y, Integer west, Integer east, Dot *to)
  -> Flag;
auto row(
  const PICTURE::Cover &from, Integer y, Integer west, Integer east, Dot *to)
  -> Flag;

auto gather(
  Block &block, const PICTURE::Tiles &from, const PICTURE::Window &window,
  const PICTURE::Window &held) -> Flag;
auto gather(
  Block &block, const PICTURE::Cover &from, const PICTURE::Window &window,
  const PICTURE::Window &held) -> Flag;

auto held(Dot dot) -> Dot;

using Dots = std::array<Dot, PICTURE::SIDE * PICTURE::SIDE>;

auto tile(const Dots &dots) -> PICTURE::Tile;

auto shade(const Dots &dots) -> PICTURE::Shade;

constexpr Whole SPREAD = 4;
struct Taps {
  Integer first = 0;
  Whole count = 0;
};

auto weigh(Reading reading, double place, double width, Float *by) -> Taps;

}  // namespace PHOTO::RESAMPLE
