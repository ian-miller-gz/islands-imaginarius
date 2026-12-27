// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../recipe.hpp"
#include "tools.handles.hpp"

namespace PHOTO::TOOLS::RESHAPE {

enum Hold { NOTHING, BOX, TURN, ROUND, FIRST, LAST };

auto held(const PICTURE::Recipe &recipe) -> Flag;

auto box(const PICTURE::Recipe &recipe) -> HANDLES::Box;

auto sized(const PICTURE::Rule &rule, const HANDLES::Box &pulled)
  -> PICTURE::Rule;

auto leaned(const PICTURE::Rule &rule, const HANDLES::Box &pulled)
  -> PICTURE::Rule;

auto knob(const PICTURE::Recipe &recipe, double least) -> PATH::Point;

auto rounded(const PICTURE::Rule &rule, PATH::Point by) -> PICTURE::Rule;

auto end(const PICTURE::Recipe &recipe, Hold which) -> PATH::Point;

auto ended(const PICTURE::Rule &rule, Hold which, PATH::Point at, Flag even)
  -> PICTURE::Rule;

struct Grip {
  Hold hold = NOTHING;
  HANDLES::Part part = HANDLES::OUTSIDE;
};

auto grip(const PICTURE::Recipe &recipe, PATH::Point at, double unit) -> Grip;

}  // namespace PHOTO::TOOLS::RESHAPE
