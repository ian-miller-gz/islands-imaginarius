// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "tools.fill.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using TOOLS::FILL::Work;

void sought(Work &work) {
  work.region = SEARCH::done(work.search);
  work.pressed = work.search.pressed;
  work.laid = count(work.region);
  work.search = {};
  if (work.smooth) {
    work.due = TOOLS::FILL::reached(work.region);
  } else {
    for (const auto &[tile, rows] : work.region.tiles) work.due.push_back(tile);
  }
  work.found = true;
}

auto covered(const Work &work, Whole tile) -> Shade {
  if (!work.reader) return whole();
  if (!work.smooth) return TOOLS::FILL::solid(rows(work.region, tile));
  return TOOLS::FILL::fringed(
    work.region, work.reader, work.pressed, work.tolerance, tile);
}

auto painted(Work &work, Whole tiles, const WORK::Share &share) -> Flag {
  const Whole parts = std::min(tiles, work.due.size() - work.next);
  Vector<Patch> made(parts);
  const auto part = [&](Whole at) {
    const Whole tile = work.due[work.next + at];
    made[at] = {
      tile, TOOLS::painted(
              work.picture, work.paint, tile, ::covered(work, tile))};
    return true;
  };
  if (!share(parts, part)) return false;
  for (Patch &patch : made) work.patches.push_back(std::move(patch));
  work.next += parts;
  return work.made = work.next == work.due.size();
}

}  // namespace

auto PHOTO::TOOLS::FILL::turn(
  Work &work, Whole tiles, const WORK::Share &share) -> Flag {
  if (work.made) return true;
  if (!work.found) {
    if (!SEARCH::turn(work.search, tiles)) return false;
    ::sought(work);
  }
  return ::painted(work, tiles, share);
}

auto PHOTO::TOOLS::FILL::GET::made(const Work &work) -> Float {
  const Float half = work.reader ? 0.5f : 0.0f;
  if (work.found)
    return half + (1.0f - half) * Float(work.next) /
                    Float(std::max<Whole>(work.due.size(), 1));
  return half * Float(work.search.open.size()) /
         Float(tiles(work.picture.size));
}
