// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <memory>

#include "tools.paint.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::TOOLS;
using COMPOSITE::Sheet;
using COMPOSITE::Stack;

auto grey(const Tile &tile) -> Tile {
  if (!tile) return tile;
  auto made = std::make_shared<Pixels>();
  Colour *to = made->data();
  for (const Colour &from : *tile) {
    const Channel light =
      Channel((from.red * 77 + from.green * 150 + from.blue * 29 + 128) / 256);
    *to++ = {light, light, light, from.alpha};
  }
  return made;
}

auto kept(const Picture &before) -> Flag {
  return before.face == BODY && layer(before, before.aimed).facts.clear;
}

auto stacked(const Paint &paint, const Tile &held, const Tile &top, Flag kept)
  -> Stack {
  Stack stack;
  if (held) stack.push_back({.tile = held});
  if (paint.manner == BEHIND)
    stack.insert(stack.begin(), Sheet{.tile = top});
  else
    stack.push_back({.tile = top, .blend = paint.blend, .atop = kept});
  return stack;
}

}  // namespace

auto PHOTO::TOOLS::full(const Picture &before, const Paint &paint, Whole tile)
  -> Tile {
  const Tile held = target(before, tile);
  Tile top = paint.source(tile, held);
  if (before.face != BODY) top = ::grey(top);
  if (paint.manner == REPLACE) return top;
  const Flag kept = ::kept(before);
  if (!top || (kept && paint.manner == BEHIND)) return held;
  if (paint.manner == ERASE) return lay(held, FULL, top, true);
  return COMPOSITE::laid(
    ::stacked(paint, held, top, kept), corner(before.size, tile));
}
