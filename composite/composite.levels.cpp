// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "composite.levels.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::COMPOSITE;

auto stepped(Levels &levels, Whole level, const WORK::Share &share) -> Flag {
  const PICTURE::Picture &now = levels.pictures[level - 1];
  PICTURE::Picture &before = levels.sources[level];
  Vector<Half> owed = halves(before, now);
  const Flag whole = share(owed.size(), [&](Whole part) {
    make(owed[part], now);
    return true;
  });
  levels.pictures[level] = joined(levels.pictures[level], now, owed);
  before = whole ? now : sourced(before, now, owed);
  return whole;
}

}  // namespace

auto PHOTO::COMPOSITE::halved(PICTURE::Size size, Whole times)
  -> PICTURE::Size {
  const Whole block = Whole{1} << times;
  return {(size.w + block - 1) / block, (size.h + block - 1) / block};
}

auto PHOTO::COMPOSITE::owed(
  const Levels &levels, const PICTURE::Picture &picture, Whole level) -> Whole {
  const PICTURE::Picture *now = &picture;
  for (Whole at = 1; at <= std::min(level, HALVES); ++at) {
    const Whole count = halves(levels.sources[at], *now).size();
    if (count != 0) return count;
    now = &levels.pictures[at];
  }
  return 0;
}

void PHOTO::COMPOSITE::follow(
  Levels &levels, const PICTURE::Picture &picture, Whole level,
  const WORK::Share &share) {
  levels.pictures.front() = picture;
  for (Whole at = 1; at <= std::min(level, HALVES); ++at)
    if (!::stepped(levels, at, share)) return;
}
