// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "path.hpp"

namespace PHOTO::PATH {

struct Seat {
  Whole line = 0, knot = 0;
  auto operator==(const Seat &) const -> Flag = default;
};

enum Part { NOTHING, AT, IN, OUT, ALONG };

struct Near {
  Part part = NOTHING;
  Seat seat;
  double share = 0;
};

auto near(
  const Path &path, Point at, double within, const Vector<Seat> &open = {})
  -> Near;

auto pieces(const Line &line) -> Whole;

auto along(const Path &path, Seat from, double share) -> Point;

auto split(Path path, Seat from, double share) -> Path;

auto parted(Path path, Seat seat) -> Path;

auto reversed(Line line) -> Line;

struct Extent {
  Point from, to;
};
auto extent(const Path &path) -> Extent;

}  // namespace PHOTO::PATH
