// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <limits>

#include "recipe.edge.internal.hpp"

namespace {
constexpr double WEST = -std::numeric_limits<double>::infinity();
}  // namespace

auto PHOTO::RECIPE::EDGE::dropped(const Plane &plane, int far) -> Vector<int> {
  const Whole wide = plane.w;
  Vector<int> made(plane.cells.size()), last(wide, -far);
  for (Whole y = 0; y < plane.h; ++y)
    for (Whole x = 0; x < wide; ++x) {
      if (plane.cells[y * wide + x] > 0.0f) last[x] = int(y);
      made[y * wide + x] = last[x];
    }
  last.assign(wide, int(plane.h) + far);
  for (Whole y = plane.h; y-- > 0;)
    for (Whole x = 0; x < wide; ++x) {
      if (plane.cells[y * wide + x] > 0.0f) last[x] = int(y);
      int &row = made[y * wide + x];
      if (last[x] - int(y) < int(y) - row) row = last[x];
    }
  return made;
}

void PHOTO::RECIPE::EDGE::raised(Vector<Arch> &arches, int x, int row, int y) {
  const double high = row - y, key = high * high + double(x) * x;
  double from = ::WEST;
  while (!arches.empty()) {
    const Arch &last = arches.back();
    from = (key - last.key) / (2.0 * (x - last.x));
    if (from > last.from) break;
    arches.pop_back();
    from = ::WEST;
  }
  arches.push_back({x, row, key, from});
}
