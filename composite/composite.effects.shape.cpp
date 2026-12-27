// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "composite.effects.internal.hpp"
#include "composite.solid.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr Float FULL = PALETTE::WHOLE;

auto byte(Float value) -> Channel { return Channel(value * ::FULL + 0.5f); }

}  // namespace

auto PHOTO::COMPOSITE::EFFECTS::covered(
  const Tile &tile, const Shade &mask, Channel density) -> Shade {
  if (!tile || (!mask && density == PALETTE::WHOLE)) return nullptr;
  if (mask == whole() || density == 0) return alpha(tile);
  static const Cells none{};
  const Cells &by = mask ? *mask : none;
  const Float part = Float(density) / ::FULL;
  Cells made;
#pragma GCC ivdep
  for (Whole at = 0; at < made.size(); ++at) {
    const Float held = 1.0f - part * (1.0f - Float(by[at]) / ::FULL);
    made[at] = Channel(Float((*tile)[at].alpha) * held + 0.5f);
  }
  return shade(made);
}

auto PHOTO::COMPOSITE::EFFECTS::opaque(const Tile &tile) -> Tile {
  if (!tile || solid(*tile)) return tile;
  auto made = std::make_shared<Pixels>(*tile);
  for (Colour &one : *made) one.alpha = PALETTE::WHOLE;
  return made;
}

auto PHOTO::COMPOSITE::EFFECTS::cut(
  const RECIPE::EDGE::Plane &plane, const Cut &cut) -> Shade {
  static const Cells none{};
  const Cells &shape = cut.shape ? *cut.shape : none;
  Cells made{};
  for (Whole y = 0; y < cut.h; ++y) {
    const Channel *covered = shape.data() + y * SIDE;
    const Float *from = plane.cells.data() + y * SIDE;
    Channel *to = made.data() + y * SIDE;
#pragma GCC ivdep
    for (Whole x = 0; x < cut.w; ++x) {
      const Float held = Float(covered[x]) / ::FULL;
      const Float bare = 1.0f - held * cut.fill;
      const Float open = (1.0f - held) / (bare > 0.0f ? bare : 1.0f);
      to[x] = ::byte(std::clamp(from[x] * open, 0.0f, 1.0f));
    }
  }
  return shade(made);
}

auto PHOTO::COMPOSITE::EFFECTS::shaded(const RECIPE::EDGE::Plane &plane)
  -> Shade {
  Cells made;
#pragma GCC ivdep
  for (Whole at = 0; at < made.size(); ++at)
    made[at] = ::byte(std::clamp(plane.cells[at], 0.0f, 1.0f));
  return shade(made);
}
