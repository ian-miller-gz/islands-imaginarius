// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "../cartridge.hpp"
#include "picture.cover.internal.hpp"
#include "picture.stack.mask.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr Float FULL = PALETTE::WHOLE;
constexpr Whole BATCH = SIDE * 4;

void thinned(Strip &strip, const Channel *mask, Float density) {
  Float *to = strip.alpha.data();
#pragma GCC ivdep
  for (Whole at = 0; at < BATCH; ++at)
    to[at] *= 1.0f - density * (1.0f - Float(mask[at]) / ::FULL);
}

}  // namespace

auto PHOTO::PICTURE::alpha(const Tile &tile) -> Shade {
  if (!tile) return nullptr;
  Cells made;
  for (Whole at = 0; at < made.size(); ++at) made[at] = (*tile)[at].alpha;
  return shade(made);
}

auto PHOTO::PICTURE::thinned(
  const Tile &tile, const Shade &mask, Channel density) -> Tile {
  if (!tile || mask == whole() || density == 0) return tile;
  if (!mask && density == PALETTE::WHOLE) return nullptr;
  const Cells &by = cells(mask);
  Pixels made;
  Strip strip;
  for (Whole at = 0; at < made.size(); at += ::BATCH) {
    load(tile->data() + at, strip);
    ::thinned(strip, by.data() + at, Float(density) / ::FULL);
    store(strip, made.data() + at);
  }
  return PICTURE::tile(made);
}
