// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>
#include <limits>

#include "picture.distance.internal.hpp"

namespace {
using namespace PHOTO;
using PICTURE::DISTANCE::Hull;

constexpr double WEST = -std::numeric_limits<double>::infinity();

void raised(Hull &hull, double at, Float high) {
  const double square = double(high) * high, key = square + at * at;
  double from = ::WEST;
  while (!hull.arches.empty()) {
    const Hull::Arch &last = hull.arches.back();
    from = (key - last.key) / (2.0 * (at - last.at));
    if (from > last.from) break;
    hull.arches.pop_back();
    from = ::WEST;
  }
  hull.arches.push_back({at, key, from, Float(square)});
}

auto first(double from, Whole wide) -> Whole {
  return Whole(std::clamp(std::ceil(from), 0.0, double(wide)));
}

void laid(const Hull &hull, Float *row, Whole wide) {
  const Whole count = hull.arches.size();
  for (Whole n = 0; n < count; ++n) {
    const Hull::Arch &arch = hull.arches[n];
    const Whole to =
      n + 1 < count ? ::first(hull.arches[n + 1].from, wide) : wide;
    const Float at = Float(arch.at), square = arch.high;
    for (int x = int(::first(arch.from, wide)); x < int(to); ++x) {
      const Float gap = Float(x) - at;
      row[x] = std::sqrt(gap * gap + square);
    }
  }
}

}  // namespace

void PHOTO::PICTURE::DISTANCE::crossed(Float *row, Whole wide, Hull &hull) {
  hull.arches.clear();
  for (Whole x = 0; x < wide; ++x)
    if (std::isfinite(row[x])) ::raised(hull, double(x), row[x]);
  ::laid(hull, row, wide);
}
