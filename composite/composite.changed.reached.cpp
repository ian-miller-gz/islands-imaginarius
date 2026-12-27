// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "composite.changed.internal.hpp"

namespace {
using namespace PHOTO;
using COMPOSITE::Marks;

void widened(
  const Marks &from, Marks &to, Whole first, Whole step, Whole count,
  Whole reach) {
  for (Whole at = 0; at < count; ++at) {
    if (!from[first + at * step]) continue;
    const Whole last = std::min(at + reach + 1, count);
    for (Whole one = at - std::min(at, reach); one < last; ++one)
      to[first + one * step] = true;
  }
}

}  // namespace

void PHOTO::COMPOSITE::reached(
  const PICTURE::Picture &picture, const PICTURE::Layer &layer, Marks own,
  Marks &marks) {
  const Whole reach =
    EFFECTS::styled(layer) ? EFFECTS::reach(layer, picture.level) : 0;
  if (reach > 0) {
    const Whole wide = PICTURE::across(picture.size);
    const Whole high = own.size() / wide;
    Marks rows(own.size()), all(own.size());
    for (Whole y = 0; y < high; ++y)
      ::widened(own, rows, y * wide, 1, wide, reach);
    for (Whole x = 0; x < wide; ++x) ::widened(rows, all, x, wide, high, reach);
    own = std::move(all);
  }
  for (Whole tile = 0; tile < marks.size(); ++tile)
    if (own[tile]) marks[tile] = true;
}
