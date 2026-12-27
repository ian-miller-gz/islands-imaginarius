// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <memory>
#include <utility>

#include "tools.heal.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::TOOLS::HEAL;

constexpr Float MOST = Float(PALETTE::WHOLE);

auto bent(Channel read, Float by) -> Channel {
  const Float made = Float(read) + by + 0.5f;
  return Channel(made < 0.0f ? 0.0f : made > ::MOST ? ::MOST : made);
}

auto repaired(const Work &work, Whole tile, const Shade &cover) -> Tile {
  const Tile held = target(work.picture, tile);
  auto made =
    held ? std::make_shared<Pixels>(*held) : std::make_shared<Pixels>();
  const Cell corner = PICTURE::corner(work.picture.size, tile);
  const Whole wide = work.grids.front().wide;
  for (Whole each = 0; each < made->size(); ++each) {
    const Cell cell = {
      corner.x + Integer(each % SIDE), corner.y + Integer(each / SIDE)};
    if ((*cover)[each] == 0 || seat(work.picture.size, cell) == NONE) continue;
    const Colour read = given(work, cell);
    if (read.alpha == 0) continue;
    const Whole at =
      Whole(cell.y - work.corner.y) * wide + Whole(cell.x - work.corner.x);
    (*made)[each] = {
      ::bent(read.red, work.values[0][at]),
      ::bent(read.green, work.values[1][at]),
      ::bent(read.blue, work.values[2][at]), read.alpha};
  }
  return PICTURE::tile(*made);
}

}  // namespace

auto PHOTO::TOOLS::HEAL::settle(Work &work, const WORK::Share &share) -> Flag {
  constexpr Channel Colour::*PARTS[] = {
    &Colour::red, &Colour::green, &Colour::blue};
  return share(3, [&](Whole part) {
    const Grid &grid = work.grids.front();
    Vector<Float> values(grid.states.size());
    for (Whole at = 0; at < values.size(); ++at) {
      if (grid.states[at] != RIM) continue;
      const Cell cell =
        moved(work.corner, {Integer(at % grid.wide), Integer(at / grid.wide)});
      values[at] =
        Float(colour(work.own, cell).*PARTS[part]) -
        Float(given(work, cell).*PARTS[part]);
    }
    solve(work.grids, values);
    work.values[part] = std::move(values);
    return true;
  });
}

auto PHOTO::TOOLS::HEAL::lay(Work &work, const WORK::Share &share) -> Flag {
  Vector<Patch> patches;
  for (const Whole tile : met(work.picture.size, box(work.cover)))
    if (shade(work.cover, tile)) patches.push_back({tile, nullptr});
  const Flag whole = share(patches.size(), [&](Whole part) {
    auto &[tile, laid] = patches[part];
    const Shade by = shade(work.cover, tile);
    laid = mixed(work.picture, tile, ::repaired(work, tile, by), by);
    return true;
  });
  if (whole) work.after = put(work.picture, patches);
  return whole;
}
