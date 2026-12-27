// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../viewport.hpp"

namespace PHOTO::RULER::SNAP {

using VIEWPORT::Cell, VIEWPORT::Point;

struct Lines {
  Vector<Float> across;
  Vector<Float> down;
};

struct Caught {
  Float by = 0.0f;
  Float line = 0.0f;
  Flag any = false;
};

auto caught(
  const Vector<Float> &edges, const Vector<Float> &lines, Float reach,
  Float pace = 0.0f) -> Caught;

auto cell(Point at, Point other) -> Cell;

}  // namespace PHOTO::RULER::SNAP
