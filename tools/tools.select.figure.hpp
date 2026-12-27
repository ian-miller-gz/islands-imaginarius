// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../path.hpp"
#include "../work.hpp"
#include "tools.select.hpp"

namespace PHOTO::TOOLS::SELECT {

enum Kind { RECTANGLE, ELLIPSE, FREEHAND };

struct Figure {
  Kind kind = RECTANGLE;
  Box box;
  Vector<PICTURE::Spot> spots;
  Flag smooth = true;
  Float feather = 0.0f;
};

auto window(const Figure &figure) -> PICTURE::Window;

auto cost(const Figure &figure, PICTURE::Size size) -> Whole;

auto made(const Figure &figure, PICTURE::Size size, const WORK::Share &share)
  -> PICTURE::Cover;

}  // namespace PHOTO::TOOLS::SELECT
