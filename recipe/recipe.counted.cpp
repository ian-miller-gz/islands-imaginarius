// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recipe.count.hpp"

using namespace PHOTO::PICTURE;

auto PHOTO::RECIPE::counted(const Picture &picture) -> Count {
  Count sum;
  for (Whole tile = 0; tile < tiles(picture.size); ++tile)
    if (const Shade by = weight(picture, tile))
      count(sum, target(picture, tile), by);
  return sum;
}
