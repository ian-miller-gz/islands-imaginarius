// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "sample.scene.hpp"

namespace {
using namespace PHOTO::SAMPLE;

constexpr Float TIERS = 13.0f, HANG = 0.30f;

}  // namespace

auto PHOTO::SAMPLE::branched(
  const Scene &scene, Whole row, Whole column, Point at) -> Float {
  const Wood &wood = scene.woods[row];
  if (under(scene, at.y, wood.tops[column]) <= 0.0f) return 0.0f;
  Float part = under(scene, at.y, wood.banks[column]);
  const Integer near = Integer(at.x / wood.pace) + REACH;
  for (Integer one = near - REACH; one <= near + REACH; ++one) {
    if (part >= 1.0f || one >= Integer(wood.trees.size())) return part;
    const Tree &tree = wood.trees[one];
    const Float away = std::abs(at.x - tree.x), down = at.y - tree.y;
    const Float tier = (down - ::HANG * away) / tree.tall * ::TIERS;
    const Float hung = 0.45f + 0.55f * (tier - std::floor(tier));
    const Float room = (down * SLIM * hung - away) * Float(scene.size.h) + 0.5f;
    part = std::max(part, std::clamp(room, 0.0f, 1.0f));
  }
  return part;
}
