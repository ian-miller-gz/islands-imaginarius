// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "path.cover.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PATH;

void whole(Sum &sum, Whole from, Whole to) {
  if (from >= to) return;
  sum.steps[from] += 1.0f;
  sum.steps[to] -= 1.0f;
}

void span(Sum &sum, double from, double to, Flag smooth) {
  const double wide = double(sum.part.size());
  from = std::max(from - sum.from, 0.0);
  to = std::min(to - sum.from, wide);
  if (!(from < to)) return;
  if (!smooth)
    return ::whole(
      sum, Whole(std::ceil(from - 0.5)), Whole(std::ceil(to - 0.5)));
  const Whole first = Whole(from), last = Whole(to);
  if (first == last) {
    sum.part[first] += Float(to - from);
    return;
  }
  sum.part[first] += Float(double(first + 1) - from);
  if (last < sum.part.size()) sum.part[last] += Float(to - double(last));
  ::whole(sum, first + 1, last);
}

}  // namespace

void PHOTO::PATH::lay(
  Sum &sum, Vector<Crossing> &crossings, Winding winding, Flag smooth) {
  std::ranges::sort(crossings, {}, &Crossing::x);
  Integer turns = 0;
  double from = 0;
  for (const Crossing &crossing : crossings) {
    const Flag before = turns != 0;
    turns = winding == EVEN ? 1 - turns : turns + crossing.way;
    if (!before) from = crossing.x;
    if (before && turns == 0) ::span(sum, from, crossing.x, smooth);
  }
}

void PHOTO::PATH::settle(Sum &sum, Float lines, Float *to) {
  const Whole wide = sum.part.size();
  Float *part = sum.part.data(), *steps = sum.steps.data();
  Float run = 0;
  for (Whole x = 0; x < wide; ++x) {
    run += steps[x];
    to[x] = std::min((run + part[x]) / lines, 1.0f);
    part[x] = steps[x] = 0;
  }
  steps[wide] = 0;
}
