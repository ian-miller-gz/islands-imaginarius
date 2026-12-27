// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "viewport.hpp"

namespace {
using namespace PHOTO::VIEWPORT;

constexpr Float HALF = 0.5f;

auto snapped(Float pan, Float corner, Float scale) -> Float {
  return (corner - std::round(corner - pan * scale)) / scale;
}

}  // namespace

auto PHOTO::VIEWPORT::pan(const Stand &stand, Span screen) -> Point {
  const Float half = ::HALF / held(stand.scale);
  return {stand.middle.x - screen.w * half, stand.middle.y - screen.h * half};
}

auto PHOTO::VIEWPORT::middle(Point pan, Span screen, Float scale) -> Point {
  const Float half = ::HALF / held(scale);
  return {pan.x + screen.w * half, pan.y + screen.h * half};
}

auto PHOTO::VIEWPORT::about(const Stand &stand, Point at, Float scale)
  -> Stand {
  if (scale == stand.scale) return {scale, stand.middle, false};
  const Float by = held(stand.scale) / held(scale);
  return {
    held(scale),
    {at.x + (stand.middle.x - at.x) * by, at.y + (stand.middle.y - at.y) * by},
    false};
}

auto PHOTO::VIEWPORT::settled(Point pan, Point corner, Float scale) -> Point {
  const Float by = held(scale);
  return {::snapped(pan.x, corner.x, by), ::snapped(pan.y, corner.y, by)};
}
