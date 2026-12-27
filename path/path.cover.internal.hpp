// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "path.cover.hpp"

namespace PHOTO::PATH {

struct Crossing {
  double x = 0;
  Integer way = 1;
};

struct Sum {
  Vector<Float> part, steps;
  double from = 0;
};

void lay(Sum &sum, Vector<Crossing> &crossings, Winding winding, Flag smooth);

void settle(Sum &sum, Float lines, Float *to);

}  // namespace PHOTO::PATH
