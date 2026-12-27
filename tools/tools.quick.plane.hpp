// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "tools.quick.internal.hpp"

namespace PHOTO::TOOLS::QUICK::PLANE {

struct Plane {
  Whole wide = 0, high = 0;
  Vector<Float> part;
  Vector<Float> ahead;
  Vector<Float> across, down;
  Vector<Float> lean;
  Vector<Float> firm;
};

auto plane(Whole wide, Whole high) -> Plane;

void settle(Plane &plane, Whole rounds);

}  // namespace PHOTO::TOOLS::QUICK::PLANE
