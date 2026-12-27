// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>

#include "../cartridge.hpp"
#include "picture.grid.hpp"

namespace PHOTO::PICTURE::DISTANCE {

struct Seeds {
  Whole wide = 0, high = 0;
  Vector<Byte> set;
};

using Share =
  std::function<Flag(Whole parts, const std::function<Flag(Whole part)> &part)>;

auto far(const Seeds &seeds, const Share &share) -> Vector<Float>;

}  // namespace PHOTO::PICTURE::DISTANCE
