// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "tools.heal.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::TOOLS::HEAL;

constexpr Float LEAST = 24, TIMES = 5;

struct Listed {
  Vector<Whole> at;
  Vector<Float> parts[3];
};

auto listed(const Work &work, const Grid &grid) -> Listed {
  Listed rim;
  for (Whole at = 0; at < grid.states.size(); ++at) {
    if (grid.states[at] != RIM) continue;
    const Cell cell =
      moved(work.corner, {Integer(at % grid.wide), Integer(at / grid.wide)});
    const Colour here = colour(work.own, cell);
    const Colour there = given(work, cell);
    rim.at.push_back(at);
    rim.parts[0].push_back(Float(here.red) - Float(there.red));
    rim.parts[1].push_back(Float(here.green) - Float(there.green));
    rim.parts[2].push_back(Float(here.blue) - Float(there.blue));
  }
  return rim;
}

auto middle(Vector<Float> values) -> Float {
  const auto half = values.begin() + Integer(values.size() / 2);
  std::ranges::nth_element(values, half);
  return *half;
}

}  // namespace

void PHOTO::TOOLS::HEAL::trim(const Work &work, Grid &grid) {
  Listed rim = ::listed(work, grid);
  if (rim.at.empty()) return;
  for (Vector<Float> &apart : rim.parts) {
    const Float usual = ::middle(apart);
    for (Float &one : apart) one = std::fabs(one - usual);
    const Float most = std::max(::LEAST, ::TIMES * ::middle(apart));
    for (Whole each = 0; each < apart.size(); ++each)
      if (apart[each] > most) grid.states[rim.at[each]] = OUT;
  }
}
