// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PHOTO::TOOLS::HEAL {

enum State : PICTURE::Channel { OUT, RIM, FREE };

struct Grid {
  Whole wide = 0, deep = 0;
  Vector<PICTURE::Channel> states;
};

auto halved(Grid grid) -> Vector<Grid>;

struct Under {
  Whole at[4];
};

auto under(const Grid &fine, Whole x, Whole y) -> Under;

auto risen(const Grid &fine, const Vector<Float> &values, const Grid &grid)
  -> Vector<Float>;

void solve(const Vector<Grid> &grids, Vector<Float> &values);

}  // namespace PHOTO::TOOLS::HEAL
