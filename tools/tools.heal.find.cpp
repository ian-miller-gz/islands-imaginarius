// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "tools.heal.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::TOOLS::HEAL;

constexpr Integer NEAR = 64, FAR = 320;

auto boxed(const Work &work) -> Window {
  const auto [from, to] = box(work.cover);
  const Integer least = std::min(to.x - from.x, to.y - from.y);
  const Integer more = std::clamp(2 * least, ::NEAR, ::FAR);
  return {
    {from.x - more, from.y - more}, {to.x + more, to.y + more}};
}

void put(const Work &work, Plate &plate, Whole at, Cell cell) {
  const Colour one = colour(work.own, cell);
  if (one.alpha == 0) return;
  plate.grid.states[at] = coverage(work.cover, cell) != 0 ? FREE : RIM;
  const Channel parts[] = {one.red, one.green, one.blue};
  for (Whole part = 0; part < 3; ++part)
    plate.colours[at * 4 + part] = Float(parts[part]);
}

auto plated(const Work &work, const Window &window) -> Plate {
  const Integer wide = window.to.x - window.from.x;
  const Integer deep = window.to.y - window.from.y;
  Plate plate;
  plate.grid = {Whole(wide), Whole(deep), {}};
  plate.grid.states.resize(Whole(wide * deep), OUT);
  plate.colours.resize(Whole(wide * deep) * 4);
  for (Integer y = REACH; y < deep - REACH; ++y)
    for (Integer x = REACH; x < wide - REACH; ++x) {
      const Cell cell = {window.from.x + x, window.from.y + y};
      if (seat(work.own.size, cell) != NONE)
        ::put(work, plate, Whole(y * wide + x), cell);
    }
  return plate;
}

}  // namespace

auto PHOTO::TOOLS::HEAL::find(Work &work, const WORK::Share &share) -> Flag {
  const Window window = ::boxed(work);
  if (!read(work.own, met(work.own.size, window), share)) return false;
  Plate plate = ::plated(work, window);
  const Vector<Channel> &states = plate.grid.states;
  if (std::ranges::find(states, RIM) == states.end()) return true;
  if (!mended(plate, share)) return false;
  work.plate = std::move(plate);
  work.from = window.from;
  work.by = Cell{};
  return true;
}
