// SPDX-License-Identifier: AGPL-3.0-or-later
#include "path.internal.hpp"

namespace {
constexpr double STRAIGHT = 1e-6;
}

auto PHOTO::PATH::corner(Point at) -> Knot { return {at, at, at, false}; }

auto PHOTO::PATH::aligned(const Knot &knot) -> Flag {
  const Point in{knot.in.x - knot.at.x, knot.in.y - knot.at.y};
  const Point out{knot.out.x - knot.at.x, knot.out.y - knot.at.y};
  const double across = in.x * out.y - in.y * out.x;
  const double against = -(in.x * out.x + in.y * out.y);
  return against > 0 && across <= against * ::STRAIGHT &&
         -across <= against * ::STRAIGHT;
}

auto PHOTO::PATH::turned(Point point, const Turn &turn) -> Point {
  return {
    turn.a * point.x + turn.c * point.y + turn.e,
    turn.b * point.x + turn.d * point.y + turn.f};
}

auto PHOTO::PATH::turned(Path path, const Turn &turn) -> Path {
  for (Line &line : path.lines)
    for (Knot &knot : line.knots)
      for (Point *point : {&knot.at, &knot.in, &knot.out})
        *point = turned(*point, turn);
  return path;
}

auto PHOTO::PATH::turned(Flat flat, const Turn &turn) -> Flat {
  for (Loop &loop : flat)
    for (Point &point : loop.points) point = turned(point, turn);
  return flat;
}
