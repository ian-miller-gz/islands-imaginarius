// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "tools.liquify.dab.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::LIQUIFY;
using VIEWPORT::Point;

constexpr Float LEAST = 0.001f;
constexpr Float BROUGHT = 0.05f;

auto still(Float value, Float least) -> Float {
  return std::fabs(value) < least ? 0.0f : value;
}

auto weighed(const Weights &weights, Float square) -> Float {
  const Float place = square * 256.0f;
  const Whole first = std::min<Whole>(Whole(place), 255);
  const Float one = weights.table[first], next = weights.table[first + 1];
  return one + (next - one) * (place - Float(first));
}

auto pulled(const Work &work, Point way, Float weight) -> Point {
  const Float side = work.tip.back ? -1.0f : 1.0f;
  const Float turn = work.dab.turn * weight * side;
  const Point by = {work.dab.by.x * weight, work.dab.by.y * weight};
  switch (work.tip.way) {
    case WARP:
      return {-by.x, -by.y};
    case PUSH:
      return {-by.y * side, by.x * side};
    case PUCKER:
      return {way.x * turn, way.y * turn};
    case BLOAT:
      return {-way.x * turn, -way.y * turn};
    default:
      break;
  }
  const Float along = std::cos(turn) - 1.0f, over = std::sin(turn);
  return {way.x * along + way.y * over, way.y * along - way.x * over};
}

void frozen(const Work &work, Float weight, Float &node) {
  const Flag frees = (work.tip.way == THAW) != work.tip.back;
  node = frees ? ::still(node * (1.0f - weight), ::BROUGHT)
               : node + weight * (1.0f - node);
}

void changed(
  const Work &work, PICTURE::Cell node, Point way, Float weight, Whole at,
  Nodes &nodes) {
  if (work.tip.way == FREEZE || work.tip.way == THAW)
    return ::frozen(work, weight, nodes.frozen[at]);
  weight *= 1.0f - nodes.frozen[at];
  if (work.tip.way == RECONSTRUCT) {
    const Float kept = 1.0f - weight * std::min(work.dab.turn, 1.0f);
    nodes.x[at] = ::still(nodes.x[at] * kept, ::BROUGHT);
    nodes.y[at] = ::still(nodes.y[at] * kept, ::BROUGHT);
    return;
  }
  const Point by = ::pulled(work, way, weight);
  const Point old = taken(
    work.plane, Float(node.x - work.plane.from.x) + by.x / Float(PITCH),
    Float(node.y - work.plane.from.y) + by.y / Float(PITCH));
  nodes.x[at] = ::still(by.x + old.x, ::LEAST);
  nodes.y[at] = ::still(by.y + old.y, ::LEAST);
}

}  // namespace

auto PHOTO::TOOLS::LIQUIFY::moved(
  const Work &work, PICTURE::Cell first, Nodes &nodes) -> Flag {
  const Float radius = work.tip.size / 2.0f, part = 1.0f / (radius * radius);
  Flag met = false;
  for (Whole at = 0; at < nodes.x.size(); ++at) {
    const PICTURE::Cell node = {
      first.x + Wide(at % KNOTS), first.y + Wide(at / KNOTS)};
    const Point way = {
      Float(node.x * Wide(PITCH)) - work.dab.at.x,
      Float(node.y * Wide(PITCH)) - work.dab.at.y};
    const Float square = (way.x * way.x + way.y * way.y) * part;
    if (square >= 1.0f) continue;
    met = true;
    ::changed(work, node, way, ::weighed(work.weights, square), at, nodes);
  }
  return met;
}
