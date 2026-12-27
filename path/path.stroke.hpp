// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "path.hpp"

namespace PHOTO::PATH {

enum Side { INSIDE, MIDDLE, OUTSIDE };

enum Join { MITRE, ROUND, BEVEL };

enum Cap { BUTT, ROUNDED, SQUARED };

struct Pen {
  double wide = 1;
  Join join = MITRE;
  Cap cap = BUTT;
};

auto stroked(const Path &path, const Pen &pen, double tolerance = 0.05) -> Flat;

}  // namespace PHOTO::PATH
