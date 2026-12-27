// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../tools.hpp"

namespace PHOTO::VIEWS::HANDLES {

enum Lines { PLAIN, THIRDS, GRID };

struct Shown {
  TOOLS::HANDLES::Box box;
  Flag framed = true;
  Flag knobs = true;
  Flag middle = false;
  Flag veil = false;
  Lines lines = PLAIN;
  Flag ruled = false;
  PICTURE::Spot from, to;
};

void show(Whole document, const Shown &shown);

auto unit(Whole region) -> double;

void wear(
  Whole region, TOOLS::HANDLES::Part part, const TOOLS::HANDLES::Box &box);

}  // namespace PHOTO::VIEWS::HANDLES
