// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "tools.stroke.form.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::STROKE;

constexpr Float FAR = 1e6f;

void went(Trail &trail, const Pace &pace, const Place &from, const Place &to) {
  if (pace.swept)
    return hand(trail, {from.x, from.y, to.x, to.y, pace.flow, true});
  const Place way = sum(to, from, -1.0f);
  const Float whole = length(way);
  Float done = pace.step - trail.carried;
  for (; done <= whole; done += pace.step) {
    const Place at = sum(from, way, whole > 0.0f ? done / whole : 0.0f);
    hand(trail, {at.x, at.y, at.x, at.y, pace.flow, false});
  }
  trail.carried = whole - (done - pace.step);
}

}  // namespace

auto PHOTO::TOOLS::STROKE::begin(PICTURE::Size size, const Tip &tip, Float flow)
  -> Trail {
  Trail trail;
  trail.size = size;
  trail.tip = held(tip);
  trail.flow = std::clamp(flow / 100.0f, 0.0f, 1.0f);
  return trail;
}

void PHOTO::TOOLS::STROKE::reach(Trail &trail, const Place &place) {
  const Place to = {
    std::clamp(place.x, -::FAR, ::FAR), std::clamp(place.y, -::FAR, ::FAR)};
  const Pace pace = STROKE::pace(trail);
  if (trail.last.empty()) {
    trail.last = {to};
    return hand(trail, {to.x, to.y, to.x, to.y, trail.flow, pace.swept});
  }
  const Place from = trail.last.back();
  if (to == from) return;
  Place last = from;
  for (const Place &next : bent(trail.last.front(), from, to)) {
    ::went(trail, pace, last, next);
    last = next;
  }
  trail.last = {from, to};
}
