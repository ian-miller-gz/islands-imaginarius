// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "composite.beneath.hpp"

namespace {
using namespace PHOTO;
constexpr Whole RUN = 64;
}  // namespace

auto PHOTO::COMPOSITE::counted(
  const PICTURE::Picture &picture, Flag shown, const WORK::Share &share,
  RECIPE::Count &sum) -> Flag {
  const Whole tiles = PICTURE::tiles(picture.size);
  Vector<RECIPE::Count> parts((tiles + ::RUN - 1) / ::RUN);
  const Flag whole = share(parts.size(), [&](Whole part) {
    const Whole from = part * ::RUN, end = std::min(from + ::RUN, tiles);
    for (Whole one = from; one < end; ++one)
      if (const PICTURE::Shade by = PICTURE::weight(picture, one))
        RECIPE::count(
          parts[part],
          shown ? tile(picture, one) : PICTURE::target(picture, one), by);
    return true;
  });
  sum = {};
  for (const RECIPE::Count &part : parts) RECIPE::add(sum, part);
  return whole;
}
