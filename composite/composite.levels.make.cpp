// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "composite.levels.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

template <typename Read>
auto four(const std::array<Whole, 4> &places, Read read) {
  std::array<decltype(read(Whole{0})), 4> four;
  for (Whole at = 0; at < 4; ++at)
    if (places[at] != NONE) four[at] = read(places[at]);
  return four;
}

auto inside(Size size, Whole tile) -> Size {
  const Cell from = corner(size, tile);
  return {
    std::min(2 * SIDE, size.w - Whole(from.x)),
    std::min(2 * SIDE, size.h - Whole(from.y))};
}

}  // namespace

auto PHOTO::COMPOSITE::under(Size size, Whole tile) -> std::array<Whole, 4> {
  const Whole wide = across(size), half = (wide + 1) / 2;
  const Whole x = tile % half * 2, y = tile / half * 2;
  const Whole high = tiles(size) / wide;
  const auto at = [&](Whole east, Whole south) {
    return x + east < wide && y + south < high ? (y + south) * wide + x + east
                                               : NONE;
  };
  return {at(0, 0), at(1, 0), at(0, 1), at(1, 1)};
}

void PHOTO::COMPOSITE::make(Half &half, const Picture &now) {
  const std::array<Whole, 4> places = under(now.size, half.tile);
  const Size inside = ::inside(now.size, places.front());
  const auto shaded = [&](const Cover &cover) {
    const auto read = [&](Whole tile) { return shade(cover, tile); };
    half.shade = halved(::four(places, read), inside);
  };
  if (half.layer == NONE) {
    shaded(*now.selection);
  } else if (half.mask) {
    shaded(*now.layers[half.layer].mask);
  } else {
    const auto read = [&](Whole tile) {
      return own(now, now.layers[half.layer], tile);
    };
    half.laid = halved(::four(places, read), inside);
  }
  half.made = true;
}
