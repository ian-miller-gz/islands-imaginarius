// SPDX-License-Identifier: AGPL-3.0-or-later
#include "composite.sheet.internal.hpp"
#include "composite.solid.hpp"

using namespace PHOTO::PICTURE;

auto PHOTO::COMPOSITE::plain(const Sheet &sheet) -> Flag {
  return sheet.act == LAY && sheet.blend == NORMAL && sheet.weight == 1.0f &&
         !sheet.mask && !sheet.atop;
}

auto PHOTO::COMPOSITE::lowest(const Stack &stack) -> Whole {
  Whole depth = 0;
  for (Whole place = stack.size(); place > 0; --place) {
    const Sheet &sheet = stack[place - 1];
    if (sheet.act == CLOSE) ++depth;
    if (sheet.act == OPEN || sheet.act == SAVE) --depth;
    if (
      depth == 0 && plain(sheet) &&
      sheet.tile->front().alpha == PALETTE::WHOLE && solid(*sheet.tile))
      return place - 1;
  }
  return 0;
}

auto PHOTO::COMPOSITE::laid(const Stack &stack, Cell corner) -> Tile {
  if (stack.empty()) return nullptr;
  const Whole from = lowest(stack);
  if (from + 1 == stack.size() && plain(stack[from])) return stack[from].tile;
  Buffers buffers;
  run(buffers, stack.data() + from, stack.data() + stack.size(), corner);
  return stored(buffers.front());
}

auto PHOTO::COMPOSITE::tile(const Picture &picture, Whole tile, const Run &run)
  -> Tile {
  return laid(stack(picture, tile, run), corner(picture.size, tile));
}
