// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "align.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr Integer LONG = Integer(SIDE);

void widened(Window &found, const Colour *row, Integer y) {
  const auto seen = [row](Integer x) { return row[x].alpha != 0; };
  Integer first = 0, last = ::LONG;
  while (first < last && !seen(first)) ++first;
  if (first == last) return;
  while (!seen(last - 1)) --last;
  found = ALIGN::joined(found, {{first, y}, {last, y + 1}});
}

}  // namespace

auto PHOTO::ALIGN::drawn(const Tiles &tiles, const WORK::Share &share)
  -> Window {
  Vector<Window> boxes(tiles.table ? tiles.table->size() : 0);
  share(boxes.size(), [&](Whole place) {
    const Tile &tile = at(tiles, place);
    if (!tile) return true;
    Window found;
    for (Integer y = 0; y < ::LONG; ++y)
      ::widened(found, tile->data() + Whole(y) * SIDE, y);
    const auto [x, y] = corner(tiles.size, place);
    boxes[place] = {
      {x + found.from.x, y + found.from.y}, {x + found.to.x, y + found.to.y}};
    return true;
  });
  Window all;
  for (const Window &box : boxes) all = joined(all, box);
  return all;
}
