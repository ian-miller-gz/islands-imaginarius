// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "tools.focus.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr Float FULL = PALETTE::WHOLE;

auto held(Integer at, Whole side) -> Whole {
  if (at < 0) return 0;
  return Whole(at) < side ? Whole(at) : side - 1;
}

struct Read {
  Whole west = 0, north = 0, across = 0;
  Vector<Tile> tiles;
  auto at(Whole x, Whole y) const -> Colour {
    const Tile &tile = tiles[(y / SIDE - north) * across + x / SIDE - west];
    return tile ? (*tile)[y % SIDE * SIDE + x % SIDE] : Colour{};
  }
};

auto taken(const SEARCH::Reader &reader, Size size, const Window &window)
  -> Read {
  Read made{
    ::held(window.from.x, size.w) / SIDE,
    ::held(window.from.y, size.h) / SIDE,
    0,
    {}};
  const Whole east = ::held(window.to.x - 1, size.w) / SIDE;
  const Whole south = ::held(window.to.y - 1, size.h) / SIDE;
  made.across = east + 1 - made.west;
  for (Whole y = made.north; y <= south; ++y)
    for (Whole x = made.west; x <= east; ++x)
      made.tiles.push_back(reader(y * across(size) + x));
  return made;
}

}  // namespace

auto PHOTO::TOOLS::FOCUS::around(
  const SEARCH::Reader &reader, Size size, Whole tile, Whole margin)
  -> RECIPE::Field {
  const auto [x, y] = corner(size, tile);
  const Integer more = Integer(margin), side = Integer(SIDE);
  RECIPE::Field made;
  made.window = {{x - more, y - more}, {x + side + more, y + side + more}};
  const Whole wide = SIDE + 2 * margin;
  for (auto *plane : {&made.red, &made.green, &made.blue, &made.alpha})
    plane->resize(wide * wide);
  const ::Read read = ::taken(reader, size, made.window);
  Whole at = 0;
  for (Integer down = made.window.from.y; down < made.window.to.y; ++down)
    for (Integer over = made.window.from.x; over < made.window.to.x; ++over) {
      const Colour one = read.at(::held(over, size.w), ::held(down, size.h));
      const Float alpha = Float(one.alpha) / ::FULL, part = alpha / ::FULL;
      made.red[at] = Float(one.red) * part;
      made.green[at] = Float(one.green) * part;
      made.blue[at] = Float(one.blue) * part;
      made.alpha[at++] = alpha;
    }
  return made;
}
