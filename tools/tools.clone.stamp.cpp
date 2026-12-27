// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "tools.clone.look.hpp"
#include "tools.stroke.trail.hpp"

using namespace PHOTO::PICTURE;

auto PHOTO::TOOLS::CLONE::stamped(const STROKE::Tip &tip, Whole side)
  -> Vector<Channel> {
  STROKE::Tip large = tip;
  large.size = Float(side);
  STROKE::Trail trail = STROKE::begin({side, side}, large, 100);
  STROKE::reach(trail, {Float(side) / 2, Float(side) / 2});
  for (auto &[tile, ground] : trail.grounds)
    STROKE::cover(*ground, trail.tip, corner(trail.size, tile));
  const Cover cover = STROKE::covered(trail);
  Vector<Channel> made(side * side);
  for (Whole at = 0; at < made.size(); ++at)
    made[at] = coverage(cover, {Integer(at % side), Integer(at / side)});
  return made;
}
