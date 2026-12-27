// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "transform.hpp"

namespace PHOTO::VIEWS::TRANSFORM {

struct Pull {
  Flag stands = false;
  Flag waits = false;
  Box from;
  TOOLS::HANDLES::Part part = TOOLS::HANDLES::OUTSIDE;
  Float clicked = -1.0f;
};

auto pull() -> Pull &;

auto caught(const PRESS::Pull &press, PICTURE::Spot by) -> PICTURE::Spot;

auto bends(TOOLS::HANDLES::Mode mode) -> Flag;

void ask(Whole document, TOOLS::HANDLES::Mode mode);

auto pulled(const PRESS::Pull &press) -> Box;

auto grip(Whole region, VIEWPORT::Point at) -> TOOLS::HANDLES::Part;

}  // namespace PHOTO::VIEWS::TRANSFORM
