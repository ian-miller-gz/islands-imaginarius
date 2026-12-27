// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "tools.brush.hpp"
#include "tools.stroke.form.hpp"

namespace {
using namespace PHOTO;

constexpr Integer SIDE = PICTURE::SIDE;

}  // namespace

void PHOTO::TOOLS::STROKE::dot(
  Plane &plane, const Tip &tip, const Leg &leg, PICTURE::Cell corner) {
  const Whole across = Whole(tip.size);
  const Depth depth = Depth(leg.flow * 65535.0f + 0.5f);
  const PICTURE::Cell from = BRUSH::seat({leg.ax, leg.ay}, across);
  const PICTURE::Cell to = BRUSH::seat({leg.bx, leg.by}, across);
  for (const PICTURE::Cell seat : PICTURE::line(from, to))
    for (Whole each = 0; each < across * across; ++each) {
      const Integer x = seat.x - corner.x + Integer(each % across);
      const Integer y = seat.y - corner.y + Integer(each / across);
      if (x < 0 || y < 0 || x >= ::SIDE || y >= ::SIDE) continue;
      Depth &held = plane[Whole(y * ::SIDE + x)];
      held = std::max(held, depth);
    }
}
