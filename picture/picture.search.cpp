// SPDX-License-Identifier: AGPL-3.0-or-later
#include <functional>
#include <utility>

#include "../cartridge.hpp"
#include "picture.search.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using SEARCH::Work;

void begun(Work &work, Whole first) {
  const Whole x = Whole(work.at.x) % SIDE, y = Whole(work.at.y) % SIDE;
  const Tile read = work.reader(first);
  work.begun = true;
  work.pressed = work.sought.value_or(read ? (*read)[y * SIDE + x] : Colour{});
  Rows seeds{};
  seeds[y] = Row{1} << x;
  Rows open = SEARCH::matched(work, read, first);
  open[y] |= seeds[y];
  work.open.emplace(first, open);
  FLOOD::reach(work.flood, first, seeds);
}

}  // namespace

auto PHOTO::PICTURE::SEARCH::begin(
  Size size, Reader reader, Cell at, const Choice &choice, Selection wall,
  std::optional<Colour> sought) -> Work {
  Work work;
  work.size = size;
  work.reader = std::move(reader);
  work.at = at;
  work.choice = choice;
  work.wall = std::move(wall);
  work.sought = sought;
  work.flood = FLOOD::create(size, choice.corners);
  return work;
}

auto PHOTO::PICTURE::SEARCH::turn(Work &work, Whole tiles) -> Flag {
  return turn(work, tiles, [](Whole parts, const auto &part) {
    for (Whole one = 0; one < parts; ++one) static_cast<void>(part(one));
    return true;
  });
}

auto PHOTO::PICTURE::SEARCH::turn(Work &work, Whole tiles, const Share &share)
  -> Flag {
  const Whole first = seat(work.size, work.at);
  if (first == NONE || (work.wall && coverage(*work.wall, work.at) == 0))
    return true;
  if (!work.begun) ::begun(work, first);
  if (work.choice.every) return taken(work, tiles, share);
  if (!ahead(work, tiles, share)) return false;
  return FLOOD::turn(
    work.flood, std::bind_front(opened, std::ref(work)), tiles);
}

auto PHOTO::PICTURE::SEARCH::done(Work &work) -> Mask {
  return std::move(work.flood.found);
}
