// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.crop.hpp"

using namespace PHOTO;

namespace {
using PICTURE::Spot;

auto carried(Spot at, Spot from, Spot to, double angle) -> Spot {
  const Spot by =
    RESAMPLE::at(RESAMPLE::turn(angle), {at.x - from.x, at.y - from.y});
  return {to.x + by.x, to.y + by.y};
}

}  // namespace

auto PHOTO::TOOLS::CROP::beneath(const Lie &lie, Spot at) -> Spot {
  return ::carried(at, lie.seat, lie.middle, lie.angle);
}

auto PHOTO::TOOLS::CROP::above(const Lie &lie, Spot at) -> Spot {
  return ::carried(at, lie.middle, lie.seat, -lie.angle);
}
