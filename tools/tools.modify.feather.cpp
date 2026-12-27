// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <cmath>

#include "tools.modify.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::MODIFY;

constexpr Float FULL = 65535.0f, LEVELS = 255.0f;
constexpr Float EXACT = 3.0f, COARSE = 32.0f;
constexpr Whole QUARTER = 4;

auto weights(Float radius) -> Vector<Float> {
  const Integer reach = Integer(std::ceil(3.0f * radius));
  Vector<Float> made;
  Float sum = 0;
  for (Integer at = -reach; at <= reach; ++at) {
    const Float gap = Float(at) / radius;
    made.push_back(std::exp(-0.5f * gap * gap));
    sum += made.back();
  }
  for (Float &one : made) one /= sum;
  return made;
}

auto width(Float radius) -> Whole {
  constexpr double PART = 1.8799712059732503;
  return Whole(std::floor(double(radius) * PART + 0.5));
}

auto blurred(Plane &plane, Float radius, const Share &share) -> Flag {
  const Flag exact = radius < ::EXACT;
  const Vector<Float> bell = exact ? ::weights(radius) : Vector<Float>{};
  const Whole wide = exact ? 0 : ::width(radius);
  const Whole last = wide + (wide % 2 == 0 ? 1 : 0);
  const Whole reach = exact ? bell.size() / 2 : (2 * wide + last - 3) / 2;
  const auto work = [&](Slab &slab) {
    if (exact) return weighed(slab, bell);
    for (const Whole one : {wide, wide, last}) boxed(slab, one, true);
  };
  return swept(plane, true, reach, work, share) &&
         swept(plane, false, reach, work, share);
}

}  // namespace

auto PHOTO::TOOLS::MODIFY::feathered(
  const Cover &cover, Float radius, const Share &share) -> Cover {
  Plane plane;
  plane.shrink = radius > ::COARSE ? ::QUARTER : 1;
  const Float by = Float(plane.shrink);
  const Window window = widened(cover, 3.0f * radius + 2.0f * by);
  if (!(radius > 0.0f) || window.to.x == 0) return cover;
  if (!opened(cover, window, ::FULL / (::LEVELS * by * by), share, plane))
    return cover;
  if (!::blurred(plane, radius / by, share)) return cover;
  return laid(
    cover, window,
    [&](Integer y, Integer from, Integer to, Channel *row) {
      enlarged(plane, y, from, to, row);
    },
    share);
}
