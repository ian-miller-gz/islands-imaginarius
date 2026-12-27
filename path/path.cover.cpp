// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "path.cover.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PATH;

constexpr Whole LINES = 16;

void cross(
  const Edges &all, Whole row, double line, Vector<Crossing> &crossings) {
  crossings.clear();
  const Edge *edges = all.edges.data();
  for (Whole at = all.first[row]; at < all.first[row + 1]; ++at) {
    const Edge &edge = edges[all.seats[at]];
    if (edge.y <= line && line < edge.end)
      crossings.push_back({edge.x + edge.slope * (line - edge.y), edge.way});
  }
}

}  // namespace

void PHOTO::PATH::cover(
  const Edges &edges, Winding winding, const PICTURE::Window &window,
  Flag smooth, Vector<Float> &rows) {
  rows.clear();
  if (window.to.x <= window.from.x || window.to.y <= window.from.y) return;
  const Whole wide = Whole(window.to.x - window.from.x);
  rows.assign(wide * Whole(window.to.y - window.from.y), 0.0f);
  if (edges.edges.empty()) return;
  const Integer end = edges.top + Integer(edges.first.size()) - 1;
  const Whole lines = smooth ? ::LINES : 1;
  Sum sum{
    Vector<Float>(wide, 0.0f), Vector<Float>(wide + 1, 0.0f),
    double(window.from.x)};
  Vector<Crossing> crossings;
  for (Integer y = std::max(window.from.y, edges.top);
       y < std::min(window.to.y, end); ++y) {
    for (Whole line = 0; line < lines; ++line) {
      const double at = double(y) + (double(line) + 0.5) / double(lines);
      ::cross(edges, Whole(y - edges.top), at, crossings);
      lay(sum, crossings, winding, smooth);
    }
    settle(sum, Float(lines), &rows[Whole(y - window.from.y) * wide]);
  }
}
