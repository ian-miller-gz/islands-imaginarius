// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "recipe.edge.internal.hpp"

namespace {
using namespace PHOTO;
using RECIPE::EDGE::Arch;
using RECIPE::EDGE::Plane;

struct Brush {
  const Plane &plane;
  Float by = 0;
  int reach = 0;
  Vector<int> rows;
};

auto hull(const Brush &brush, Whole y, Vector<Arch> &arches) -> Flag {
  arches.clear();
  const int *rows = brush.rows.data() + y * brush.plane.w;
  for (int x = 0; x < int(brush.plane.w); ++x)
    if (std::abs(rows[x] - int(y)) <= brush.reach)
      RECIPE::EDGE::raised(arches, x, rows[x], int(y));
  return !arches.empty();
}

auto touched(const Brush &brush, const Arch &near, int x, int y) -> Float {
  const int wide = int(brush.plane.w), high = int(brush.plane.h);
  Float most = 0;
  for (int v = std::max(near.y - 1, 0); v < std::min(near.y + 2, high); ++v)
    for (int u = std::max(near.x - 1, 0); u < std::min(near.x + 2, wide); ++u) {
      const Float part = brush.plane.cells[Whole(v * wide + u)];
      if (part <= 0.0f) continue;
      const int across = u - x, down = v - y;
      const Float away = std::sqrt(Float(across * across + down * down));
      most = std::max(most, brush.by + part - away);
    }
  return std::min(most, 1.0f);
}

auto laid(const Brush &brush, const Arch &near, int x, int y) -> Float {
  const int across = near.x - x, down = near.y - y;
  const Float square = Float(across * across + down * down);
  const Float far = brush.by + 1.0f, close = std::max(brush.by - 1.0f, 0.0f);
  if (square >= far * far) return 0.0f;
  if (square <= close * close && brush.by >= 1.0f) return 1.0f;
  return ::touched(brush, near, x, y);
}

}  // namespace

auto PHOTO::RECIPE::EDGE::grown(const Plane &plane, Float by, Whole rim)
  -> Plane {
  const int reach = int(std::ceil(by)) + 1;
  const ::Brush brush{plane, by, reach, dropped(plane, reach + 1)};
  Plane made{plane.w - 2 * rim, plane.h - 2 * rim, {}};
  made.cells.assign(made.w * made.h, 0.0f);
  Vector<Arch> arches;
  for (Whole y = 0; y < made.h; ++y) {
    if (!::hull(brush, y + rim, arches)) continue;
    Whole at = 0;
    for (Whole x = 0; x < made.w; ++x) {
      const int from = int(x + rim);
      while (at + 1 < arches.size() && arches[at + 1].from <= from) ++at;
      made.cells[y * made.w + x] =
        ::laid(brush, arches[at], from, int(y + rim));
    }
  }
  return made;
}
