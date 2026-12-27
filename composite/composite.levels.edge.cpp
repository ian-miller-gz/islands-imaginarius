// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "../cartridge.hpp"
#include "composite.levels.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

template <typename Each>
void walked(Size inside, Each each) {
  for (Whole y = 0; 2 * y < inside.h; ++y)
    for (Whole x = 0; 2 * x < inside.w; ++x) {
      const Whole east = std::min(2 * x + 2, inside.w);
      const Whole south = std::min(2 * y + 2, inside.h);
      each(
        y * SIDE + x,
        Window{
          {Integer(2 * x), Integer(2 * y)}, {Integer(east), Integer(south)}});
    }
}

template <typename Each>
void gathered(const Window &window, Each each) {
  for (Whole y = Whole(window.from.y); y < Whole(window.to.y); ++y)
    for (Whole x = Whole(window.from.x); x < Whole(window.to.x); ++x)
      each(y / SIDE * 2 + x / SIDE, y % SIDE * SIDE + x % SIDE);
}

auto near(Whole value, Whole by) -> Channel {
  return Channel((value + by / 2) / by);
}

}  // namespace

auto PHOTO::COMPOSITE::edged(const std::array<Tile, 4> &tiles, Size inside)
  -> Tile {
  Pixels made{};
  ::walked(inside, [&](Whole at, const Window &window) {
    Whole red = 0, green = 0, blue = 0, alpha = 0, count = 0;
    ::gathered(window, [&](Whole tile, Whole place) {
      ++count;
      if (!tiles[tile]) return;
      const Colour one = (*tiles[tile])[place];
      red += Whole(one.red) * one.alpha;
      green += Whole(one.green) * one.alpha;
      blue += Whole(one.blue) * one.alpha;
      alpha += one.alpha;
    });
    const Channel whole = ::near(alpha, count);
    if (whole != 0)
      made[at] = {
        ::near(red, alpha), ::near(green, alpha), ::near(blue, alpha), whole};
  });
  return PICTURE::tile(made);
}

auto PHOTO::COMPOSITE::halved(const std::array<Shade, 4> &shades, Size inside)
  -> Shade {
  if (std::ranges::count(shades, nullptr) == 4) return nullptr;
  if (std::ranges::count(shades, whole()) == 4) return whole();
  Cells made{};
  ::walked(inside, [&](Whole at, const Window &window) {
    Whole sum = 0, count = 0;
    ::gathered(window, [&](Whole tile, Whole place) {
      ++count;
      sum += shades[tile] ? (*shades[tile])[place] : 0;
    });
    made[at] = ::near(sum, count);
  });
  return PICTURE::shade(made);
}
