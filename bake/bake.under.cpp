// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "../cartridge.hpp"
#include "bake.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr Whole BATCH = COMPOSITE::BATCH;

auto opaque(const Tile &tile) -> Tile {
  auto made = std::make_shared<Pixels>(*tile);
  for (Colour &one : *made)
    if (one.alpha > 0) one.alpha = PALETTE::WHOLE;
  return made;
}

auto blended(
  const BAKE::Work &work, Whole tile, const Tile &under, const Tile &after)
  -> Tile {
  const Blend blend = work.want.blend;
  if (!under || !after || blend == NORMAL || blend == DISSOLVE) return after;
  const COMPOSITE::Stack stack = {
    {.tile = under}, {.tile = ::opaque(after), .blend = blend}};
  const Tile laid = COMPOSITE::laid(stack, corner(work.before.size, tile));
  auto made = std::make_shared<Pixels>(*laid);
  for (Whole at = 0; at < made->size(); ++at)
    (*made)[at].alpha = (*after)[at].alpha;
  return made;
}

void loaded(const Tile &tile, Whole from, Strip &strip) {
  if (!tile) return void(strip = {});
  load(tile->data() + from, strip);
  for (auto *plane : {&strip.red, &strip.green, &strip.blue})
    for (Whole at = 0; at < BATCH; ++at) (*plane)[at] *= strip.alpha[at];
}

void kept(const Tile &under, const Tile &after, Pixels &made) {
  for (Whole at = 0; at < made.size(); ++at) {
    const Colour one = under ? (*under)[at] : Colour{};
    if (one == (after ? (*after)[at] : Colour{})) made[at] = one;
  }
}

}  // namespace

auto PHOTO::BAKE::faded(const Work &work, Whole tile) -> Tile {
  const Tile after = target(work.before, tile);
  const Tile under = target(work.want.under->pictures.front(), tile);
  if (after == under) return after;
  const Tile top = ::blended(work, tile, under, after);
  const Cell place = corner(work.before.size, tile);
  Pixels made;
  for (Whole from = 0; from < made.size(); from += ::BATCH) {
    COMPOSITE::Amount by;
    by.fill(Float(work.want.opacity) / Float(PALETTE::WHOLE));
    if (work.want.blend == DISSOLVE)
      COMPOSITE::grain(by, {place.x, place.y + Integer(from / SIDE)});
    Strip below, above;
    ::loaded(under, from, below);
    ::loaded(top, from, above);
    COMPOSITE::blend(below, above, by);
    COMPOSITE::straighten(below);
    store(below, made.data() + from);
  }
  ::kept(under, after, made);
  return PICTURE::tile(made);
}
