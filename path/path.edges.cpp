// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <utility>

#include "path.cover.hpp"
#include "path.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PATH;

void add(Vector<Edge> &edges, Point from, Point to) {
  const Integer way = from.y < to.y ? 1 : -1;
  if (way < 0) std::swap(from, to);
  const double slope = (to.x - from.x) / (to.y - from.y);
  if (!std::isfinite(slope) || !std::isfinite(from.x)) return;
  const double top = std::max(from.y, -FAR), end = std::min(to.y, FAR);
  if (!(top < end)) return;
  edges.push_back({from.x + slope * (top - from.y), top, slope, end, way});
}

auto rows(const Edge &edge) -> std::pair<Integer, Integer> {
  return {Integer(std::floor(edge.y)), Integer(std::ceil(edge.end))};
}

void count(Edges &all) {
  Integer top = Integer(FAR), end = -Integer(FAR);
  for (const Edge &edge : all.edges) {
    const auto [from, to] = ::rows(edge);
    top = std::min(top, from);
    end = std::max(end, to);
  }
  all.top = top;
  all.first.assign(Whole(end - top) + 1, 0);
  for (const Edge &edge : all.edges) {
    const auto [from, to] = ::rows(edge);
    for (Integer row = from; row < to; ++row) ++all.first[Whole(row - top) + 1];
  }
  for (Whole row = 1; row < all.first.size(); ++row)
    all.first[row] += all.first[row - 1];
}

void seat(Edges &all) {
  ::count(all);
  all.seats.resize(all.first.back());
  Vector<Whole> next = all.first;
  for (Whole place = 0; place < all.edges.size(); ++place) {
    const auto [from, to] = ::rows(all.edges[place]);
    for (Integer row = from; row < to; ++row)
      all.seats[next[Whole(row - all.top)]++] = place;
  }
}

}  // namespace

auto PHOTO::PATH::edges(const Flat &flat) -> Edges {
  Edges all;
  for (const Loop &loop : flat)
    for (Whole place = 0; place < loop.points.size(); ++place)
      ::add(
        all.edges, loop.points[place],
        loop.points[(place + 1) % loop.points.size()]);
  if (!all.edges.empty()) ::seat(all);
  return all;
}
