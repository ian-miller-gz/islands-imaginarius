// SPDX-License-Identifier: AGPL-3.0-or-later
#include "tools.heal.hpp"

#include <algorithm>
#include <utility>

#include "tools.heal.internal.hpp"

using namespace PHOTO::PICTURE;

auto PHOTO::TOOLS::HEAL::given(const Work &work, Cell cell) -> Colour {
  const auto &[grid, colours, trusts, aims, sources] = work.plate;
  if (grid.states.empty())
    return colour(
      work.other ? *work.other : work.own, moved(cell, *work.by));
  const Whole x = Whole(cell.x - work.from.x), y = Whole(cell.y - work.from.y);
  const Whole at = y * grid.wide + x;
  if (x >= grid.wide || y >= grid.deep || grid.states[at] == OUT) return {};
  const auto part = [&](Whole each) {
    return Channel(std::clamp(colours[at * 4 + each] + 0.5f, 0.0f, 255.0f));
  };
  return {part(0), part(1), part(2), colour(work.own, cell).alpha};
}

auto PHOTO::TOOLS::HEAL::begin(
  const Picture &picture, const Cover &cover, SEARCH::Reader own,
  std::optional<CLONE::From> from, Float size) -> std::shared_ptr<Work> {
  Work work{
    .picture = picture,
    .cover = cover,
    .own = ground(std::move(own), picture.size),
    .size = size};
  if (from) {
    work.by = from->by;
    work.other = ground(std::move(from->reader), from->size);
  }
  return std::make_shared<Work>(std::move(work));
}

auto PHOTO::TOOLS::HEAL::turn(Work &work, const WORK::Share &share) -> Flag {
  switch (work.step) {
    case Work::SEEK:
      if (work.by)
        work.step = Work::GATHER;
      else if (find(work, share))
        work.step = work.by ? Work::GATHER : Work::MADE;
      break;
    case Work::GATHER:
      if (gather(work, share)) work.step = Work::SETTLE;
      break;
    case Work::SETTLE:
      if (settle(work, share)) work.step = Work::LAY;
      break;
    case Work::LAY:
      if (lay(work, share)) work.step = Work::MADE;
      break;
    case Work::MADE:
      break;
  }
  return work.step == Work::MADE;
}

auto PHOTO::TOOLS::HEAL::done(const Work &work) -> std::optional<Picture> {
  if (work.step != Work::MADE || !work.by) return std::nullopt;
  return work.after;
}
