// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <mutex>
#include <utility>

#include "../cartridge.hpp"
#include "tools.pose.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto drawn(const Pixels &tile) -> Window {
  Integer west = SIDE, north = SIDE, east = 0, south = 0;
  for (Integer y = 0; y < Integer(SIDE); ++y) {
    const Colour *row = tile.data() + Whole(y) * SIDE;
    Integer first = 0, last = SIDE;
    while (first < last && row[first].alpha == 0) ++first;
    while (last > first && row[last - 1].alpha == 0) --last;
    if (first == last) continue;
    west = std::min(west, first);
    east = std::max(east, last);
    north = std::min(north, y);
    south = y + 1;
  }
  return {{west, north}, {east, south}};
}

auto roots(const Picture &picture) -> Vector<Whole> {
  Vector<Whole> asked = picture.chosen;
  asked.insert(asked.begin(), picture.aimed);
  const Vector<Whole> all = asked;
  std::erase_if(asked, [&](Whole layer) {
    const Whole at = place(picture, layer);
    return at == NONE || std::ranges::any_of(all, [&](Whole other) {
             const auto [from, count] = TREE::span(picture, other);
             return other != layer && at >= from && at < from + count;
           });
  });
  return asked;
}

}  // namespace

auto PHOTO::TOOLS::POSE::twinned(Picture picture) -> Picture {
  Vector<Whole> made;
  for (const Whole layer : ::roots(picture)) {
    Edit edit = STACK::doubled(picture, layer);
    if (none(edit)) continue;
    picture = std::move(edit.after);
    made.push_back(picture.aimed);
  }
  if (made.empty()) return picture;
  const Whole first = made.front();
  aim(picture, first, std::move(made), BODY);
  return picture;
}

auto PHOTO::TOOLS::POSE::joined(const Window &one, const Window &other)
  -> Window {
  if (one.to.x <= one.from.x || one.to.y <= one.from.y) return other;
  if (other.to.x <= other.from.x || other.to.y <= other.from.y) return one;
  return {
    {std::min(one.from.x, other.from.x), std::min(one.from.y, other.from.y)},
    {std::max(one.to.x, other.to.x), std::max(one.to.y, other.to.y)}};
}

auto PHOTO::TOOLS::POSE::drawn(const Tiles &tiles, const WORK::Share &share)
  -> Window {
  Vector<Window> boxes(tiles.table ? tiles.table->size() : 0);
  share(boxes.size(), [&](Whole tile) {
    const Tile &held = at(tiles, tile);
    if (!held) return true;
    const Cell by = corner(tiles.size, tile);
    const auto [from, to] = ::drawn(*held);
    boxes[tile] = {{by.x + from.x, by.y + from.y}, {by.x + to.x, by.y + to.y}};
    return true;
  });
  Window all;
  for (const Window &box : boxes) all = joined(all, box);
  return all;
}
