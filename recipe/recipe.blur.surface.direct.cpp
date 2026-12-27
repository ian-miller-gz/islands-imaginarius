// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "recipe.blur.surface.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE::SURFACE;

struct Sums {
  explicit Sums(Whole count) : weight(count), level(count) {}
  Vector<Float> weight, level;
};

struct Rows {
  const Float *here, *level, *alpha;
};

void add(const Rows &rows, Float width, Sums &sums) {
  const Float slope = 1.0f / width;
  for (Whole at = 0; at < sums.weight.size(); ++at) {
    const Float apart = std::fabs(rows.level[at] - rows.here[at]);
    const Float share = std::max(0.0f, 1.0f - apart * slope) * rows.alpha[at];
    sums.weight[at] += share;
    sums.level[at] += share * rows.level[at];
  }
}

}  // namespace

auto PHOTO::RECIPE::SURFACE::direct(
  const Source &from, const Reach &reach, const PICTURE::Window &window)
  -> Vector<Float> {
  const Integer radius = Integer(std::lround(reach.radius));
  const Integer wide = from.window.to.x - from.window.from.x;
  const Whole across = Whole(window.to.x - window.from.x);
  Vector<Float> made;
  for (Integer y = window.from.y; y < window.to.y; ++y) {
    Sums sums(across);
    const Integer here =
      (y - from.window.from.y) * wide + window.from.x - from.window.from.x;
    const Float *level = from.levels.data() + here;
    const Float *alpha = from.alpha.data() + here;
    for (Integer down = -radius; down <= radius; ++down)
      for (Integer at = -radius; at <= radius; ++at) {
        const Integer step = down * wide + at;
        ::add({level, level + step, alpha + step}, reach.width, sums);
      }
    for (Whole at = 0; at < across; ++at)
      made.push_back(sums.level[at] / std::max(sums.weight[at], 1e-12f));
  }
  return made;
}
