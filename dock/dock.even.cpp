// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "dock.internal.hpp"

namespace {
using namespace PHOTO::DOCK;

constexpr Float HALF = 0.501f;

auto space(const Vector<Want> &wants, Float room) -> Float {
  Whole present = 0, folded = 0;
  for (const Want &want : wants) {
    present += want.share > 0;
    folded += want.share > 0 && want.folded;
  }
  if (present == 0) return 0;
  return std::max(0.f, room - BAR * Float(present - 1) - HEAD * Float(folded));
}

auto pinned(
  const Vector<Want> &wants, Vector<Flag> &free, Vector<Float> &depths)
  -> Flag {
  Flag any = false;
  for (Whole at = 0; at < wants.size(); ++at) {
    if (!free[at] || depths[at] >= wants[at].least) continue;
    depths[at] = wants[at].least;
    free[at] = false;
    any = true;
  }
  return any;
}

void divide(
  const Vector<Want> &wants, const Vector<Flag> &free, Vector<Float> &depths,
  Float left, Float Want::*weight) {
  Float whole = 0;
  for (Whole at = 0; at < wants.size(); ++at)
    if (free[at])
      whole += wants[at].*weight;
    else if (open(wants[at]))
      left -= depths[at];
  for (Whole at = 0; at < wants.size(); ++at)
    if (free[at] && whole > 0) depths[at] = left * wants[at].*weight / whole;
}

auto spread(const Vector<Want> &wants, Float space) -> Vector<Float> {
  Vector<Float> depths(wants.size(), 0);
  Vector<Flag> free;
  Float least = 0;
  for (const Want &want : wants) {
    free.push_back(open(want));
    least += open(want) ? want.least : 0;
  }
  const Flag low = least >= space;
  do ::divide(wants, free, depths, space, low ? &Want::least : &Want::share);
  while (!low && ::pinned(wants, free, depths));
  return depths;
}

}  // namespace

auto PHOTO::DOCK::open(const Want &want) -> Flag {
  return want.share > 0 && !want.folded;
}

auto PHOTO::DOCK::even(const Vector<Want> &wants, Float room) -> Vector<Float> {
  const Float space = ::space(wants, room);
  Vector<Float> depths = ::spread(wants, space);
  Float edge = 0, left = space;
  Whole last = wants.size();
  for (Whole at = 0; at < wants.size(); ++at) {
    if (!open(wants[at])) {
      depths[at] = wants[at].share > 0 ? HEAD : 0;
      continue;
    }
    const Float before = std::floor(edge + ::HALF);
    edge += depths[at];
    depths[at] = std::floor(edge + ::HALF) - before;
    left -= depths[at];
    last = at;
  }
  if (last < wants.size()) depths[last] += left;
  return depths;
}
