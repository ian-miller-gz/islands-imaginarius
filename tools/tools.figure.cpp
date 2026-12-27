// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.figure.hpp"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace {
using namespace PHOTO;
using PATH::Point;
using TOOLS::FIGURE::Box;

constexpr double EIGHTH = std::numbers::pi / 4;

auto settled(Point at) -> Point { return {std::round(at.x), std::round(at.y)}; }

auto eighth(Point way) -> Point {
  const double part =
    std::round(std::atan2(way.y, way.x) / ::EIGHTH) * ::EIGHTH;
  const double x = std::round(std::cos(part)), y = std::round(std::sin(part));
  const double length =
    std::round((way.x * x + way.y * y) / (std::abs(x) + std::abs(y)));
  return {x * length, y * length};
}

auto seated(double at, double thick) -> double {
  return std::fmod(std::round(thick), 2) != 0 ? std::floor(at) + 0.5
                                              : std::round(at);
}

}  // namespace

auto PHOTO::TOOLS::FIGURE::boxed(Point from, Point to, Manner manner) -> Box {
  const Point first = ::settled(from), last = ::settled(to);
  Point way{last.x - first.x, last.y - first.y};
  const double most = std::max(std::abs(way.x), std::abs(way.y));
  if (manner.even)
    way = {
      std::copysign(most, to.x - from.x), std::copysign(most, to.y - from.y)};
  const Point other =
    manner.centred ? Point{first.x - way.x, first.y - way.y} : first;
  const Point end{first.x + way.x, first.y + way.y};
  return {
    std::min(other.x, end.x), std::min(other.y, end.y),
    std::abs(end.x - other.x), std::abs(end.y - other.y)};
}

auto PHOTO::TOOLS::FIGURE::lined(
  Point from, Point to, Manner manner, double thick) -> Box {
  Point first = ::settled(from);
  const Point last = ::settled(to);
  Point way{last.x - first.x, last.y - first.y};
  if (manner.even) way = ::eighth(way);
  if (way.y == 0) first.y = ::seated(from.y, thick);
  if (way.x == 0) first.x = ::seated(from.x, thick);
  if (!manner.centred) return {first.x, first.y, way.x, way.y};
  return {first.x - way.x, first.y - way.y, 2 * way.x, 2 * way.y};
}
