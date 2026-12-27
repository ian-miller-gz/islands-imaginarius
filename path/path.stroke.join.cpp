// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <numbers>
#include <utility>

#include "path.stroke.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PATH;

constexpr double LEAST = 0.25;

auto area(const Vector<Point> &points) -> double {
  double sum = 0;
  Point last = points.back();
  for (const Point &point : points) {
    sum += last.x * point.y - point.x * last.y;
    last = point;
  }
  return sum;
}

auto swung(Point at, Point arm, double angle) -> Point {
  const double c = std::cos(angle), s = std::sin(angle);
  return {at.x + arm.x * c - arm.y * s, at.y + arm.x * s + arm.y * c};
}

void slice(Flat &flat, const Nib &nib, Point at, Point arm, double angle) {
  const double steps = std::max(std::ceil(std::abs(angle) / nib.step), 1.0);
  Vector<Point> points{at};
  for (double step = 0; step <= steps; ++step)
    points.push_back(::swung(at, arm, angle * step / steps));
  put(flat, std::move(points));
}

}  // namespace

void PHOTO::PATH::put(Flat &flat, Vector<Point> points) {
  const double area = ::area(points);
  if (area == 0) return;
  if (area < 0) std::ranges::reverse(points);
  flat.push_back({std::move(points), true});
}

void PHOTO::PATH::join(
  Flat &flat, const Nib &nib, Point at, Point before, Point after, Flag knot) {
  const double turn = std::atan2(
    before.x * after.y - before.y * after.x,
    before.x * after.x + before.y * after.y);
  const double half = std::cos(turn / 2);
  for (const double side : {nib.half, -nib.half}) {
    const Point arm{-before.y * side, before.x * side};
    if (!knot || nib.join == ROUND) {
      ::slice(flat, nib, at, arm, turn);
      continue;
    }
    Vector<Point> points{at, ::swung(at, arm, 0)};
    const Flag outer = (turn < 0) == (side > 0);
    if (outer && nib.join == MITRE && half >= ::LEAST)
      points.push_back(::swung(at, {arm.x / half, arm.y / half}, turn / 2));
    points.push_back(::swung(at, arm, turn));
    put(flat, std::move(points));
  }
}

void PHOTO::PATH::cap(Flat &flat, const Nib &nib, Point at, Point way) {
  const Point arm{way.y * nib.half, -way.x * nib.half};
  const Point out{way.x * nib.half, way.y * nib.half};
  if (nib.cap == ROUNDED) ::slice(flat, nib, at, arm, std::numbers::pi);
  if (nib.cap != SQUARED) return;
  put(
    flat, {{at.x + arm.x, at.y + arm.y},
           {at.x + arm.x + out.x, at.y + arm.y + out.y},
           {at.x - arm.x + out.x, at.y - arm.y + out.y},
           {at.x - arm.x, at.y - arm.y}});
}
