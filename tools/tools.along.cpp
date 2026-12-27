// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.along.hpp"

#include <algorithm>
#include <cmath>

using namespace PHOTO;

namespace {

auto away(PATH::Point one, PATH::Point other) -> double {
  return std::hypot(other.x - one.x, other.y - one.y);
}

auto length(const Vector<PATH::Point> &points) -> double {
  double sum = 0;
  for (Whole at = 1; at < points.size(); ++at)
    sum += ::away(points[at - 1], points[at]);
  return sum;
}

}  // namespace

auto PHOTO::TOOLS::ALONG::places(const PATH::Loop &loop, double step)
  -> Vector<PATH::Point> {
  Vector<PATH::Point> points = loop.points;
  if (points.empty()) return {};
  if (loop.closed) points.push_back(points.front());
  const double all = ::length(points);
  const Whole count = std::max(Whole(std::ceil(all / step)), Whole{1});
  Vector<PATH::Point> made = {points.front()};
  double gone = 0;
  Whole at = 1;
  for (Whole one = 1; one < count; ++one) {
    const double wanted = all * double(one) / double(count);
    while (gone + ::away(points[at - 1], points[at]) < wanted)
      gone += ::away(points[at - 1], points[at]), ++at;
    const PATH::Point &from = points[at - 1], &to = points[at];
    const double part = (wanted - gone) / ::away(from, to);
    made.push_back(
      {from.x + (to.x - from.x) * part, from.y + (to.y - from.y) * part});
  }
  if (all > 0) made.push_back(points.back());
  return made;
}
