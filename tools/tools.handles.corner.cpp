// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "tools.handles.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::HANDLES;

constexpr PICTURE::Window UNIT = {{0, 0}, {64, 64}};

auto along(Spot by, Spot from, Spot to) -> Spot {
  const Spot way{to.x - from.x, to.y - from.y};
  const double square = way.x * way.x + way.y * way.y;
  const double part = square > 0 ? (by.x * way.x + by.y * way.y) / square : 0;
  return {way.x * part, way.y * part};
}

auto length(Spot by) -> double { return std::hypot(by.x, by.y); }

void add(Spot &corner, Spot by, double times = 1) {
  corner.x += by.x * times;
  corner.y += by.y * times;
}

struct Edge {
  Whole corner = 0, neighbour = 0;
  Spot by;
};

auto edge(const Pull &pull) -> Edge {
  const Corners &corners = pull.start.corners;
  const Whole corner = pull.part / 2, next = (corner + 1) % 4;
  const Whole last = (corner + 3) % 4;
  const Spot one = ::along(pull.by, corners[corner], corners[next]);
  const Spot other = ::along(pull.by, corners[corner], corners[last]);
  if (::length(one) >= ::length(other)) return {corner, next, one};
  return {corner, last, other};
}

}  // namespace

auto PHOTO::TOOLS::HANDLES::bent(const Box &start, const Corners &corners)
  -> Box {
  if (!RESAMPLE::convex(corners)) return {corners, start.middle};
  const RESAMPLE::Matrix lie = RESAMPLE::times(
    RESAMPLE::matrix(::UNIT, corners),
    RESAMPLE::inverse(RESAMPLE::matrix(::UNIT, start.corners)));
  return {corners, RESAMPLE::at(lie, start.middle)};
}

auto PHOTO::TOOLS::HANDLES::distorted(const Pull &pull) -> Box {
  Corners corners = pull.start.corners;
  const Whole corner = pull.part / 2;
  ::add(corners[corner], pull.by);
  if (!cornered(pull.part)) ::add(corners[(corner + 1) % 4], pull.by);
  return bent(pull.start, corners);
}

auto PHOTO::TOOLS::HANDLES::skewed(const Pull &pull) -> Box {
  Corners corners = pull.start.corners;
  if (cornered(pull.part)) {
    const Edge edge = ::edge(pull);
    ::add(corners[edge.corner], edge.by);
    return bent(pull.start, corners);
  }
  const Whole one = pull.part / 2, other = (one + 1) % 4;
  const Spot by = ::along(pull.by, corners[one], corners[other]);
  for (const Whole corner : {one, other}) ::add(corners[corner], by);
  if (pull.chord.alt)
    for (const Whole corner : {(one + 2) % 4, (one + 3) % 4})
      ::add(corners[corner], by, -1);
  return bent(pull.start, corners);
}

auto PHOTO::TOOLS::HANDLES::receding(const Pull &pull) -> Box {
  Corners corners = pull.start.corners;
  const Edge edge = ::edge(pull);
  ::add(corners[edge.corner], edge.by);
  ::add(corners[edge.neighbour], edge.by, -1);
  return bent(pull.start, corners);
}
