// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <optional>

#include "picture.frame.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using Shown = std::function<Tile(Whole tile)>;

auto rings(Size size) -> Vector<Whole> {
  const Whole wide = across(size), all = tiles(size), high = all / wide;
  Vector<Whole> order(all);
  for (Whole tile = 0; tile < all; ++tile) order[tile] = tile;
  std::ranges::stable_sort(order, {}, [wide, high](Whole tile) {
    const Whole x = tile % wide, y = tile / wide;
    return std::min({x, y, wide - 1 - x, high - 1 - y});
  });
  return order;
}

auto differing(const Tile &pixels, Colour rim, Cell from, Cell to) -> Window {
  Window box{to, from};
  for (Integer y = from.y; y < to.y; ++y)
    for (Integer x = from.x; x < to.x; ++x) {
      const Whole place = Whole(y - from.y) * SIDE + Whole(x - from.x);
      if ((pixels ? (*pixels)[place] : Colour{}) == rim) continue;
      box.from = {std::min(box.from.x, x), std::min(box.from.y, y)};
      box.to = {std::max(box.to.x, x + 1), std::max(box.to.y, y + 1)};
    }
  return box;
}

auto found(Size size, const Shown &shown, Colour rim) -> std::optional<Window> {
  std::optional<Window> all;
  const Cell most = window(size).to;
  for (const Whole tile : ::rings(size)) {
    const Cell from = corner(size, tile);
    const Integer step = SIDE;
    const Cell to{
      std::min(from.x + step, most.x), std::min(from.y + step, most.y)};
    if (
      all && from.x >= all->from.x && from.y >= all->from.y &&
      to.x <= all->to.x && to.y <= all->to.y)
      continue;
    const Window one = ::differing(shown(tile), rim, from, to);
    if (one.to.x <= one.from.x) continue;
    if (!all) all = one;
    all->from = {
      std::min(all->from.x, one.from.x), std::min(all->from.y, one.from.y)};
    all->to = {std::max(all->to.x, one.to.x), std::max(all->to.y, one.to.y)};
  }
  return all;
}

}  // namespace

auto PHOTO::PICTURE::FRAME::rim(
  const Picture &picture, const std::function<Tile(Whole tile)> &shown,
  Frame &frame) -> Flag {
  const Tile first = shown(0);
  const Colour corner = first ? first->front() : Colour{};
  for (const Colour rim : {Colour{}, corner}) {
    const std::optional<Window> box = ::found(picture.size, shown, rim);
    if (!box || framed(*box) == whole(picture)) continue;
    frame = framed(*box);
    return true;
  }
  return false;
}
