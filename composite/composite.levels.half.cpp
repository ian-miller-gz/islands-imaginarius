// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cstring>
#include <memory>

#include "../cartridge.hpp"
#include "composite.levels.internal.hpp"
#include "composite.levels.mean.hpp"
#include "composite.solid.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using Quad = std::array<Tile, 4>;

constexpr Whole HALF = SIDE / 2;
constexpr Size WHOLE = {2 * SIDE, 2 * SIDE};

auto even(const Quad &quad) -> Flag {
  const Tile &one = quad.front();
  return one && std::ranges::count(quad, one) == 4 &&
         std::memcmp(
           one->data(), one->data() + 1, sizeof(Pixels) - sizeof(Colour)) == 0;
}

void quartered(const Tile &tile, Colour *to) {
  const Flag full = COMPOSITE::solid(*tile);
  for (Whole y = 0; y < HALF; ++y) {
    const Colour *row = tile->data() + 2 * y * SIDE;
    const auto mean = full ? COMPOSITE::meant : COMPOSITE::weighed;
    mean({row, row + SIDE}, to + y * SIDE);
  }
}

}  // namespace

auto PHOTO::COMPOSITE::halved(const Quad &tiles, Size inside) -> Tile {
  if (std::ranges::count(tiles, nullptr) == 4) return nullptr;
  if (inside.w % 2 != 0 || inside.h % 2 != 0) return edged(tiles, inside);
  if (inside == ::WHOLE && ::even(tiles)) return tiles.front();
  auto made = std::make_shared<Pixels>();
  for (Whole at = 0; at < 4; ++at)
    if (tiles[at])
      ::quartered(
        tiles[at], made->data() + at / 2 * HALF * SIDE + at % 2 * HALF);
  return std::ranges::all_of(
           *made, [](const Colour &one) { return one.alpha == 0; })
           ? nullptr
           : Tile(std::move(made));
}
