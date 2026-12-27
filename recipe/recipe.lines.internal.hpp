// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.lines.hpp"

namespace PHOTO::RECIPE::LINES {

using Four = std::array<double, 4>;

struct Extent {
  Integer line = 0, lines = 0, cell = 0, cells = 0;
};

struct Table {
  Extent extent;
  Vector<Four> sums;
};

auto extent(const Vector<Path> &paths) -> Extent;
auto table(Reader &from, const Way &way, Whole band, const Extent &extent)
  -> Table;

auto mean(const Table &table, const Path &path) -> Four;

auto sampled(const Field &field, const Spot &at) -> std::array<Float, 4>;

}  // namespace PHOTO::RECIPE::LINES
