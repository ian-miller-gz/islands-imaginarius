// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "tools.stroke.hpp"

namespace {
using namespace PHOTO;

constexpr Float SLOWEST = 0.25f;
constexpr Float NEAR = 0.005f;

}  // namespace

auto PHOTO::TOOLS::STROKE::follow(
  Followed &followed, const Place &hand, Float smoothing, Float seconds)
  -> Place {
  const Float part = smoothing / 100.0f;
  const Float slow = ::SLOWEST * part * part;
  const Float x = hand.x - followed.at.x, y = hand.y - followed.at.y;
  if (!followed.begun || slow <= 0.0f || std::hypot(x, y) < ::NEAR) {
    followed = {hand, true};
    return hand;
  }
  const Float way = 1.0f - std::exp(-std::max(seconds, 0.0f) / slow);
  followed.at = {
    followed.at.x + x * way, followed.at.y + y * way, hand.pressure};
  return followed.at;
}
