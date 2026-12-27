// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "tools.stroke.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::TOOLS::STROKE;

struct Making {
  Ground *ground = nullptr;
  Full *full = nullptr;
  Patch patch;
  Flag made = false;
};

auto lies(const Stroke &stroke, Whole tile) -> Flag {
  const auto &[from, to] = stroke.seen;
  const Cell at = corner(stroke.before.size, tile);
  return at.x < to.x && at.x + Integer(SIDE) > from.x && at.y < to.y &&
         at.y + Integer(SIDE) > from.y;
}

auto taken(Stroke &stroke) -> Vector<Making> {
  Vector<Whole> tiles = std::exchange(stroke.trail.stale, {});
  std::ranges::stable_partition(
    tiles, [&](Whole tile) { return ::lies(stroke, tile); });
  Vector<Making> makings;
  makings.reserve(tiles.size());
  for (const Whole tile : tiles)
    makings.push_back(
      {.ground = stroke.trail.grounds.at(tile).get(),
       .full = &stroke.fulls[tile],
       .patch = {tile, nullptr}});
  return makings;
}

void made(const Stroke &stroke, Making &making) {
  const Whole tile = making.patch.tile;
  const Cell corner = PICTURE::corner(stroke.before.size, tile);
  cover(*making.ground, stroke.trail.tip, corner);
  if (!making.full->made)
    *making.full = {TOOLS::full(stroke.before, stroke.paint, tile), true};
  making.patch.laid = mixed(
    stroke.before, tile, making.full->tile,
    TOOLS::thinned(stroke.paint, shade(stroke.trail, tile), corner));
  making.made = true;
}

}  // namespace

auto PHOTO::TOOLS::STROKE::turn(Stroke &stroke, const WORK::Share &share)
  -> const Picture & {
  Vector<Making> makings = ::taken(stroke);
  if (makings.empty()) return stroke.drawn;
  static_cast<void>(share(makings.size(), [&](Whole part) {
    ::made(stroke, makings[part]);
    return true;
  }));
  Vector<Patch> patches;
  for (Making &making : makings)
    if (making.made)
      patches.push_back(std::move(making.patch));
    else
      stroke.trail.stale.push_back(making.patch.tile);
  stroke.drawn = put(stroke.drawn, patches);
  return stroke.drawn;
}
