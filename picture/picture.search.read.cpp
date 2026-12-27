// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "picture.search.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using SEARCH::Share;
using SEARCH::Work;

auto walled(const Work &work, Whole tile) -> Rows {
  Rows free = inside(work.size, tile);
  if (!work.wall) return free;
  const Rows wall = rows(*work.wall, tile, 1);
  for (Whole y = 0; y < SIDE; ++y) free[y] &= wall[y];
  return free;
}

auto sought(const Work &work, Whole tile) -> Rows {
  if (::walled(work, tile) == Rows{}) return {};
  return SEARCH::matched(work, work.reader(tile), tile);
}

auto shared(const Work &work, const Vector<Whole> &due, const Share &share)
  -> Vector<Rows> {
  Vector<Rows> made(due.size());
  const Flag whole = share(due.size(), [&](Whole part) {
    const auto held = work.open.find(due[part]);
    made[part] =
      held == work.open.end() ? ::sought(work, due[part]) : held->second;
    return true;
  });
  return whole ? made : Vector<Rows>{};
}

}  // namespace

auto PHOTO::PICTURE::SEARCH::matched(
  const Work &work, const Tile &read, Whole tile) -> Rows {
  Rows free = ::walled(work, tile);
  const Rows like = matches(read, work.pressed, work.choice.tolerance);
  for (Whole y = 0; y < SIDE; ++y) free[y] &= like[y];
  return free;
}

auto PHOTO::PICTURE::SEARCH::opened(Work &work, Whole tile) -> const Rows & {
  const auto [open, first] = work.open.try_emplace(tile, Rows{});
  if (first) open->second = ::sought(work, tile);
  return open->second;
}

auto PHOTO::PICTURE::SEARCH::ahead(Work &work, Whole tiles, const Share &share)
  -> Flag {
  const FLOOD::Flood &flood = work.flood;
  Vector<Whole> due;
  const Whole last = std::min(flood.waiting.size(), flood.next + tiles);
  for (Whole one = flood.next; one < last; ++one)
    if (!work.open.contains(flood.waiting[one]))
      due.push_back(flood.waiting[one]);
  if (due.size() < 2) return true;
  std::ranges::sort(due);
  const auto rest = std::ranges::unique(due);
  due.erase(rest.begin(), rest.end());
  const Vector<Rows> made = ::shared(work, due, share);
  for (Whole one = 0; one < made.size(); ++one)
    work.open.emplace(due[one], made[one]);
  return made.size() == due.size();
}

auto PHOTO::PICTURE::SEARCH::taken(Work &work, Whole tiles, const Share &share)
  -> Flag {
  const Whole last = PICTURE::tiles(work.size);
  Vector<Whole> due;
  for (Whole one = work.next; one < last && due.size() < tiles; ++one)
    due.push_back(one);
  const Vector<Rows> made = ::shared(work, due, share);
  for (Whole one = 0; one < made.size(); ++one)
    put(work.flood.found, due[one], made[one]);
  work.next += made.size();
  return work.next == last;
}
