// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "picture.frame.hpp"

namespace {

using namespace PHOTO;
using PICTURE::FRAME::FAR;

auto placed(Wide from, Whole was, Whole now, Whole place) -> Wide {
  const Wide room = Wide(was) - Wide(now);
  return std::clamp(from + Wide(place) * room / 2, -::FAR, ::FAR);
}

}  // namespace

auto PHOTO::PICTURE::FRAME::placed(
  const Frame &from, Whole w, Whole h, Place place) -> Frame {
  const Whole wide = std::clamp<Whole>(w, 1, MOST);
  const Whole high = std::clamp<Whole>(h, 1, MOST);
  return {
    ::placed(from.x, from.w, wide, place.across),
    ::placed(from.y, from.h, high, place.down), wide, high};
}
