// SPDX-License-Identifier: AGPL-3.0-or-later
#include "ruler.snap.hpp"

#include <cmath>

namespace {
using namespace PHOTO;
using namespace PHOTO::RULER;

void met(SNAP::Caught &best, Float edge, Float line, Float reach) {
  const Float by = line - edge, far = std::abs(by);
  if (far > reach) return;
  const Float held = std::abs(best.by);
  if (best.any && (far > held || (far == held && line >= best.line))) return;
  best = {by, line, true};
}

auto ended(Float at, Float other) -> Integer {
  return at <= other ? Integer(std::floor(at)) : Integer(std::ceil(at)) - 1;
}

}  // namespace

auto PHOTO::RULER::SNAP::caught(
  const Vector<Float> &edges, const Vector<Float> &lines, Float reach,
  Float pace) -> Caught {
  Caught best;
  for (const Float edge : edges) {
    for (const Float line : lines) ::met(best, edge, line, reach);
    if (pace <= 0.0f) continue;
    const Float under = std::floor(edge / pace) * pace;
    ::met(best, edge, under, reach);
    ::met(best, edge, under + pace, reach);
  }
  return best;
}

auto PHOTO::RULER::SNAP::cell(Point at, Point other) -> Cell {
  return {::ended(at.x, other.x), ::ended(at.y, other.y)};
}
