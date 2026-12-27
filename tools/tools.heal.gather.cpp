// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <utility>

#include "tools.heal.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::TOOLS::HEAL;

auto boxed(const Work &work, Integer more, Cell by) -> Window {
  const auto [from, to] = box(work.cover);
  return {
    {from.x - more + by.x, from.y - more + by.y},
    {to.x + more + by.x, to.y + more + by.y}};
}

auto stated(const Work &work) -> Grid {
  const auto [from, to] = ::boxed(work, 2, {});
  const Whole wide = Whole(to.x - from.x), deep = Whole(to.y - from.y);
  Grid grid{wide, deep, Vector<Channel>(wide * deep, OUT)};
  const auto each = [&](auto act) {
    for (Whole y = 1; y + 1 < deep; ++y)
      for (Whole x = 1; x + 1 < wide; ++x)
        act(y * wide + x, Cell{from.x + Integer(x), from.y + Integer(y)});
  };
  each([&](Whole at, Cell cell) {
    if (coverage(work.cover, cell) != 0) grid.states[at] = FREE;
  });
  each([&](Whole at, Cell cell) {
    const Channel *state = grid.states.data() + at;
    const Flag beside = state[-1] == FREE || state[1] == FREE ||
                        *(state - wide) == FREE || state[wide] == FREE;
    if (
      *state != FREE && beside && colour(work.own, cell).alpha != 0 &&
      given(work, cell).alpha != 0)
      grid.states[at] = RIM;
  });
  return grid;
}

}  // namespace

auto PHOTO::TOOLS::HEAL::gather(Work &work, const WORK::Share &share) -> Flag {
  const Window there = ::boxed(work, 1, *work.by);
  Ground &other = work.other ? *work.other : work.own;
  if (
    !read(work.own, met(work.own.size, ::boxed(work, 1, {})), share) ||
    !read(other, met(other.size, there), share))
    return false;
  work.corner = ::boxed(work, 2, {}).from;
  Grid grid = ::stated(work);
  if (!work.other) trim(work, grid);
  work.grids = halved(std::move(grid));
  return true;
}
