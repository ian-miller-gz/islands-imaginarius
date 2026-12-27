// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "tools.liquify.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using RECIPE::Lane;

constexpr Float FULL = PALETTE::WHOLE, VEIL = 0.35f;
constexpr Lane RED = {FULL * FULL, 0.0f, 0.0f, FULL};

struct Source {
  Size size;
  Integer x = 0, y = 0;
  Whole across = 0;
  Vector<Tile> tiles;
};

auto held(Integer at, Whole side) -> Integer {
  return std::clamp<Integer>(at, 0, Integer(side) - 1);
}

auto source(
  const Picture &before, Cell corner, const TOOLS::LIQUIFY::Drawn &from)
  -> Source {
  const auto [west, east] = std::ranges::minmax(from.x);
  const auto [north, south] = std::ranges::minmax(from.y);
  const auto tile = [](Integer at, Float by, Whole side) {
    return ::held(at + Integer(std::floor(by)), side) / Integer(SIDE);
  };
  const Integer end = Integer(SIDE) + 1;
  const Size size = before.size;
  Source made{
    size, tile(corner.x - 1, west, size.w), tile(corner.y - 1, north, size.h),
    0, {}};
  const Integer x = tile(corner.x + end, east, size.w);
  const Integer y = tile(corner.y + end, south, size.h);
  made.across = Whole(x - made.x + 1);
  for (Integer row = made.y; row <= y; ++row)
    for (Integer at = made.x; at <= x; ++at)
      made.tiles.push_back(
        target(before, Whole(row) * across(size) + Whole(at)));
  return made;
}

auto lane(const Source &source, Integer x, Integer y) -> Lane {
  constexpr Integer SIDE = PICTURE::SIDE;
  x = ::held(x, source.size.w);
  y = ::held(y, source.size.h);
  const Whole row = Whole(y / SIDE - source.y), at = Whole(x / SIDE - source.x);
  const Tile &tile = source.tiles[row * source.across + at];
  if (!tile) return Lane{};
  const Colour &one = (*tile)[Whole(y % SIDE * SIDE + x % SIDE)];
  const Lane straight = {
    Float(one.red), Float(one.green), Float(one.blue), 1.0f};
  return straight * Float(one.alpha);
}

auto between(const Source &source, Float x, Float y) -> Lane {
  const Float left = std::floor(x), top = std::floor(y);
  const Float east = x - left, south = y - top;
  const Integer i = Integer(left), j = Integer(top);
  const Lane a = ::lane(source, i, j), b = ::lane(source, i + 1, j);
  const Lane c = ::lane(source, i, j + 1), d = ::lane(source, i + 1, j + 1);
  const Lane north = a + (b - a) * east;
  return north + (c + (d - c) * east - north) * south;
}

auto colour(Lane sum) -> Colour {
  if (sum[3] < 0.5f) return {};
  const Lane made = sum / Lane{sum[3], sum[3], sum[3], 1.0f} + 0.5f;
  return {
    Channel(made[0]), Channel(made[1]), Channel(made[2]), Channel(made[3])};
}

}  // namespace

auto PHOTO::TOOLS::LIQUIFY::drawn(
  const Picture &before, Whole tile, const Drawn &from, Flag veiled) -> Tile {
  const Cell corner = PICTURE::corner(before.size, tile);
  const Source source = ::source(before, corner, from);
  Pixels made{};
  for (Whole at = 0; at < made.size(); ++at) {
    const Float x = Float(corner.x + Integer(at % SIDE)) + from.x[at];
    const Float y = Float(corner.y + Integer(at / SIDE)) + from.y[at];
    Lane sum = ::between(source, x, y);
    if (veiled) sum += (::RED - sum) * (from.frozen[at] * ::VEIL);
    made[at] = ::colour(sum);
  }
  return PICTURE::tile(made);
}
