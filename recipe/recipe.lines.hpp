// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.reader.hpp"

namespace PHOTO::RECIPE::LINES {

struct Spot {
  double x = 0, y = 0;
};

struct Path {
  double length = 0;
  Whole band = 0;
  double line = 0, from = 0, to = 0;
};

struct Stem {
  Spot root, step;
};

struct Step {
  double cosine = 1, sine = 0;
  Spot shift;
};

struct Way {
  Spot middle;
  Flag rays = false;
  std::function<Path(const Spot &pixel)> path;
  std::function<Stem(Whole band, Integer place)> stem;
  std::function<Step(double share)> step;
  Whole finer = 1;
};

constexpr double SHORT = 16;
constexpr Integer STRIP = 64;

void averaged(Reader &from, const Way &way, Field &to);

}  // namespace PHOTO::RECIPE::LINES
