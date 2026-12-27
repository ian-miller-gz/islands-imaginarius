// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <numbers>

#include "path.internal.hpp"
#include "path.stroke.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PATH;

constexpr double SAME = 1e-9;

auto apart(Point from, Point to, Flag knots, double least) -> Flag {
  return far(from, to) > (knots ? ::SAME : least);
}

auto thinned(const Walk &walk, double least) -> Walk {
  Walk thin{.closed = walk.closed};
  Vector<Point> &points = thin.points;
  Vector<Flag> &knots = thin.knots;
  for (Whole place = 0; place < walk.points.size(); ++place) {
    const Point point = walk.points[place];
    const Flag knot = walk.knots[place];
    if (
      points.empty() ||
      ::apart(points.back(), point, knot && knots.back(), least)) {
      points.push_back(point);
      knots.push_back(knot);
    } else if (knot && !knots.back()) {
      points.back() = point;
      knots.back() = true;
    }
  }
  while (thin.closed && points.size() > 1 &&
         !::apart(points.back(), points.front(), knots.back(), least)) {
    points.pop_back();
    knots.pop_back();
  }
  return thin;
}

auto way(Point from, Point to) -> Point {
  const double length = far(from, to);
  return {(to.x - from.x) / length, (to.y - from.y) / length};
}

void piece(Flat &flat, const Nib &nib, Point from, Point to) {
  const Point along = ::way(from, to);
  const double x = -along.y * nib.half, y = along.x * nib.half;
  put(
    flat, {{from.x + x, from.y + y},
           {from.x - x, from.y - y},
           {to.x - x, to.y - y},
           {to.x + x, to.y + y}});
}

void dot(Flat &flat, const Nib &nib, Point at) {
  cap(flat, nib, at, {1, 0});
  cap(flat, nib, at, {-1, 0});
}

void stroke(Flat &flat, const Nib &nib, const Walk &walk) {
  const Vector<Point> &points = walk.points;
  const Whole count = points.size(), pieces = count - (walk.closed ? 0 : 1);
  if (count == 1) return ::dot(flat, nib, points[0]);
  for (Whole place = 0; place < pieces; ++place) {
    const Point at = points[(place + 1) % count];
    ::piece(flat, nib, points[place], at);
    if (place + 1 == pieces && !walk.closed) break;
    join(
      flat, nib, at, ::way(points[place], at),
      ::way(at, points[(place + 2) % count]), walk.knots[(place + 1) % count]);
  }
  if (walk.closed) return;
  cap(flat, nib, points[0], ::way(points[1], points[0]));
  cap(
    flat, nib, points[count - 1], ::way(points[count - 2], points[count - 1]));
}

}  // namespace

auto PHOTO::PATH::stroked(const Path &path, const Pen &pen, double tolerance)
  -> Flat {
  Flat flat;
  if (!(pen.wide > 0)) return flat;
  Nib nib{pen.wide / 2, pen.join, pen.cap, std::numbers::pi / 2};
  if (nib.half > tolerance)
    nib.step = std::min(nib.step, 2 * std::acos(1 - tolerance / nib.half));
  const double least = std::min(0.25, 5 * tolerance);
  for (const Line &line : path.lines)
    if (!line.knots.empty())
      ::stroke(flat, nib, ::thinned(walked(line, tolerance), least));
  return flat;
}
