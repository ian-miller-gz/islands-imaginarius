// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.figure.hpp"

namespace PHOTO::RECIPE::FIGURE {

struct Box {
  PHOTO::PATH::Point middle;
  double w = 0, h = 0, angle = 0;
};

auto boxed(const PICTURE::Rule &rule) -> Box;
auto seated(const PICTURE::Rule &rule, const Box &box) -> PICTURE::Rule;

auto scaled(const PICTURE::Rule &rule, const Scale &scale) -> PICTURE::Rule;

}  // namespace PHOTO::RECIPE::FIGURE
