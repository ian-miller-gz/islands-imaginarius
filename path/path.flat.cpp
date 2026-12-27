// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "path.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PATH;

constexpr double PIECES = 1000;

auto bend(Point a, Point b, Point c) -> double {
  return std::hypot(a.x - 2 * b.x + c.x, a.y - 2 * b.y + c.y);
}

auto pieces(const Knot &from, const Knot &to, double tolerance) -> Whole {
  if (from.out == from.at && to.in == to.at) return 1;
  const double most =
    std::max(::bend(from.at, from.out, to.in), ::bend(from.out, to.in, to.at));
  const double count = std::ceil(std::sqrt(0.75 * most / tolerance));
  return count < PIECES ? std::max(Whole(count), Whole{1}) : Whole(PIECES);
}

auto along(const Knot &from, const Knot &to, double t) -> Point {
  const double s = 1 - t;
  const double a = s * s * s, b = 3 * s * s * t, c = 3 * s * t * t;
  const double d = t * t * t;
  return {
    a * from.at.x + b * from.out.x + c * to.in.x + d * to.at.x,
    a * from.at.y + b * from.out.y + c * to.in.y + d * to.at.y};
}

}  // namespace

auto PHOTO::PATH::far(Point from, Point to) -> double {
  return std::hypot(to.x - from.x, to.y - from.y);
}

auto PHOTO::PATH::walked(const Line &line, double tolerance) -> Walk {
  Walk walk{.closed = line.closed};
  const Whole count = line.knots.size();
  for (Whole place = 0; place < count; ++place) {
    const Knot &from = line.knots[place];
    walk.points.push_back(from.at);
    walk.knots.push_back(true);
    if (place + 1 == count && !line.closed) break;
    const Knot &to = line.knots[(place + 1) % count];
    const Whole steps = ::pieces(from, to, tolerance);
    for (Whole step = 1; step < steps; ++step) {
      walk.points.push_back(::along(from, to, double(step) / double(steps)));
      walk.knots.push_back(false);
    }
  }
  return walk;
}

auto PHOTO::PATH::flat(const Path &path, double tolerance) -> Flat {
  Flat flat;
  for (const Line &line : path.lines) {
    if (line.knots.empty()) continue;
    flat.push_back({walked(line, tolerance).points, line.closed});
  }
  return flat;
}
