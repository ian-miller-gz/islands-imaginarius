// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cstdint>

#include "recipe.median.hpp"

namespace PHOTO::RECIPE::MEDIAN {

using Byte = std::uint8_t;
constexpr Whole ROOM = 16;

struct Bytes {
  Whole wide = 0, deep = 0;
  std::array<Vector<Byte>, 3> planes;
  Vector<Byte> counted;
  Flag whole = true;
};

void sorted(const Bytes &from, Whole channel, Byte *to);
void counted(const Bytes &from, Whole channel, Whole radius, Byte *to);

}  // namespace PHOTO::RECIPE::MEDIAN
