// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <limits>

#include "picture.distance.internal.hpp"

namespace {
using namespace PHOTO;
using PICTURE::DISTANCE::Seeds;

constexpr Whole LANES = 64;
constexpr Float NEVER = std::numeric_limits<Float>::infinity();

auto parts(Whole lines) -> Whole { return (lines + LANES - 1) / LANES; }

void dropped(const Seeds &seeds, Whole part, Float *made) {
  const Whole from = part * LANES, wide = seeds.wide;
  const Whole count = std::min(LANES, wide - from);
  Vector<Float> last(count, ::NEVER);
  for (Whole y = 0; y < seeds.high; ++y) {
    const Byte *set = seeds.set.data() + y * wide + from;
    Float *line = made + y * wide + from;
    for (Whole x = 0; x < count; ++x)
      line[x] = last[x] = set[x] != 0 ? 0.0f : last[x] + 1.0f;
  }
  for (Whole y = seeds.high; y-- > 0;) {
    Float *line = made + y * wide + from;
    for (Whole x = 0; x < count; ++x)
      line[x] = last[x] = std::min(line[x], last[x] + 1.0f);
  }
}

}  // namespace

auto PHOTO::PICTURE::DISTANCE::far(const Seeds &seeds, const Share &share)
  -> Vector<Float> {
  Vector<Float> made(seeds.wide * seeds.high);
  const auto down = [&](Whole part) {
    ::dropped(seeds, part, made.data());
    return true;
  };
  const auto over = [&](Whole part) {
    Hull hull;
    const Whole last = std::min((part + 1) * ::LANES, seeds.high);
    for (Whole y = part * ::LANES; y < last; ++y)
      crossed(made.data() + y * seeds.wide, seeds.wide, hull);
    return true;
  };
  if (!share(::parts(seeds.wide), down)) return {};
  if (!share(::parts(seeds.high), over)) return {};
  return made;
}
