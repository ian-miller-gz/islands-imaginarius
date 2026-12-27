// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "picture.distance.hpp"

namespace PHOTO::PICTURE::DISTANCE {

struct Hull {
  struct Arch {
    double at = 0, key = 0, from = 0;
    Float high = 0;
  };
  Vector<Arch> arches;
};

void crossed(Float *row, Whole wide, Hull &hull);

}  // namespace PHOTO::PICTURE::DISTANCE
