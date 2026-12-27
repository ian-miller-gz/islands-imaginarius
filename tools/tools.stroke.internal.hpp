// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "tools.stroke.trail.hpp"

namespace PHOTO::TOOLS::STROKE {

struct Full {
  PICTURE::Tile tile;
  Flag made = false;
};

struct Stroke {
  PICTURE::Picture before, drawn;
  Paint paint;
  Trail trail;
  Map<Whole, Full> fulls;
  PICTURE::Window seen;
};

}  // namespace PHOTO::TOOLS::STROKE
