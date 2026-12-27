// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.hpp"

namespace PHOTO::RECIPE {

void count(Count &sum, const PICTURE::Tile &tile, const PICTURE::Shade &by);

void add(Count &sum, const Count &part);

struct Read {
  Float mean = 0, deviation = 0;
  Whole median = 0;
  Whole pixels = 0;
  Whole darkest = 0, lightest = 0;
};
auto read(const std::array<Whole, 256> &channel) -> Read;

auto heights(const std::array<Whole, 256> &channel) -> std::array<Float, 256>;

}  // namespace PHOTO::RECIPE
