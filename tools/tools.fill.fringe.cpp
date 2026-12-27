// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <bit>

#include "tools.fill.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using TOOLS::FILL::Around;

constexpr Float FULL = Float(PALETTE::WHOLE);
constexpr Whole LAST = SIDE - 1;
constexpr Float SOFT = 16.0f;

auto beside(const Mask &region, Whole tile, Integer x, Integer y) -> Rows {
  const auto [left, top] = corner(region.size, tile);
  const Integer side = Integer(SIDE);
  const Whole other = seat(region.size, {left + x * side, top + y * side});
  return other == NONE ? Rows{} : rows(region, other);
}

auto edged(const Mask &region, Whole tile, const Rows &own) -> Rows {
  const Rows west = ::beside(region, tile, -1, 0);
  const Rows east = ::beside(region, tile, 1, 0);
  const Rows north = ::beside(region, tile, 0, -1);
  const Rows south = ::beside(region, tile, 0, 1);
  const Rows inner = inside(region.size, tile);
  Rows edge{};
  for (Whole y = 0; y < SIDE; ++y) {
    const Row above = y == 0 ? north[LAST] : own[y - 1];
    const Row below = y == LAST ? south[0] : own[y + 1];
    const Row across = own[y] << 1 | own[y] >> 1 | west[y] >> LAST |
                       (east[y] & 1) << LAST;
    edge[y] = (above | below | across) & ~own[y] & inner[y];
  }
  return edge;
}

auto shared(Around &around, Integer x, Integer y, Whole tolerance) -> Channel {
  const Float own = around.at(x, y), most = Float(tolerance);
  Float beyond = own;
  for (Integer down = -1; down <= 1; ++down)
    for (Integer over = -1; over <= 1; ++over)
      beyond = std::max(beyond, around.at(x + over, y + down));
  const Float like = 1.0f - (own - most) / (most / 2.0f + ::SOFT);
  const Float part = beyond > 0.0f ? 1.0f - own / beyond : 1.0f;
  const Float held = std::clamp(std::max(like, part), 0.0f, 1.0f);
  return Channel(held * ::FULL + 0.5f);
}

}  // namespace

auto PHOTO::TOOLS::FILL::solid(const Rows &rows) -> Shade {
  if (rows == PICTURE::FULL) return whole();
  Cells cells{};
  for (Whole y = 0; y < SIDE; ++y)
    for (Row row = rows[y]; row != 0; row &= row - 1)
      cells[y * SIDE + Whole(std::countr_zero(row))] = PALETTE::WHOLE;
  return shade(cells);
}

auto PHOTO::TOOLS::FILL::fringed(
  const Mask &region, const SEARCH::Reader &read, Colour pressed,
  Whole tolerance, Whole tile) -> Shade {
  const Rows own = rows(region, tile), edge = ::edged(region, tile, own);
  const Shade held = solid(own);
  if (edge == Rows{}) return held;
  Cells cells = held ? *held : Cells{};
  Around around{region.size, read, pressed, tile};
  for (Whole y = 0; y < SIDE; ++y)
    for (Row row = edge[y]; row != 0; row &= row - 1) {
      const Whole x = Whole(std::countr_zero(row));
      cells[y * SIDE + x] =
        ::shared(around, Integer(x), Integer(y), tolerance);
    }
  return shade(cells);
}

auto PHOTO::TOOLS::FILL::fringed(
  const Mask &region, const SEARCH::Reader &read, Colour pressed,
  Whole tolerance) -> Cover {
  Vector<Dab> dabs;
  for (const Whole tile : reached(region))
    dabs.push_back({tile, fringed(region, read, pressed, tolerance, tile)});
  return with(Cover{region.size, 0, nullptr}, dabs);
}
