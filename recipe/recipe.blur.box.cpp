// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "recipe.blur.hpp"

namespace {
using namespace PHOTO;
using RECIPE::BLUR::Plane;

struct Ends {
  explicit Ends(Float radius)
      : whole(Whole(radius)),
        part(double(radius) - double(whole)),
        share(1.0 / (2.0 * double(radius) + 1.0)) {}
  Whole whole;
  double part, share;
};

void across(Plane &plane, const Ends &ends) {
  const Whole reach = ends.whole + 1, wide = plane.w;
  Vector<Float> line(wide + 2 * reach);
  Vector<double> sums(line.size() + 1);
  for (Whole y = 0; y < plane.h; ++y) {
    Float *to = plane.cells.data() + y * wide;
    std::fill_n(line.begin(), reach, to[0]);
    std::copy_n(to, wide, line.begin() + Integer(reach));
    std::fill_n(line.end() - Integer(reach), reach, to[wide - 1]);
    for (Whole at = 0; at < line.size(); ++at)
      sums[at + 1] = sums[at] + double(line[at]);
    for (Whole x = 0; x < wide; ++x) {
      const Whole last = x + 2 * reach;
      const double rim = double(line[x]) + double(line[last]);
      to[x] = Float((sums[last] - sums[x + 1] + ends.part * rim) * ends.share);
    }
  }
}

void down(Plane &plane, const Ends &ends) {
  const Integer reach = Integer(ends.whole);
  const Vector<Float> from = plane.cells;
  const auto row = [&](Integer y) {
    const Integer held = std::clamp<Integer>(y, 0, Integer(plane.h) - 1);
    return from.data() + Whole(held) * plane.w;
  };
  Vector<double> sums(plane.w);
  for (Integer y = -reach; y <= reach; ++y)
    for (Whole x = 0; x < plane.w; ++x) sums[x] += double(row(y)[x]);
  for (Integer y = 0; y < Integer(plane.h); ++y) {
    Float *to = plane.cells.data() + Whole(y) * plane.w;
    const Float *north = row(y - reach - 1), *gone = row(y - reach);
    const Float *south = row(y + reach + 1);
    for (Whole x = 0; x < plane.w; ++x) {
      const double rim = double(north[x]) + double(south[x]);
      to[x] = Float((sums[x] + ends.part * rim) * ends.share);
      sums[x] += double(south[x]) - double(gone[x]);
    }
  }
}

}  // namespace

void PHOTO::RECIPE::BLUR::box(Plane &plane, Float radius) {
  if (!(radius > 0.0f) || plane.cells.empty()) return;
  const Ends ends(radius);
  ::across(plane, ends);
  ::down(plane, ends);
}
