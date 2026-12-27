// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "convert.tiles.hpp"

#include <algorithm>
#include <cstring>
#include <utility>

#include "convert.turned.hpp"

namespace {
using namespace PHOTO;
using PICTURE::Colour, PICTURE::Pixels, PICTURE::SIDE;

constexpr Whole DEEP = sizeof(Colour);
static_assert(DEEP == 4);

auto row(const Byte *from, Integer step, Whole count, Colour *to)
  -> std::pair<Whole, Whole> {
  Whole all = PALETTE::WHOLE, any = 0;
  if (step == 1) std::memcpy(static_cast<void *>(to), from, count * ::DEEP);
  if (step != 1)
    for (Whole x = 0; x < count; ++x, from += step * Integer(::DEEP))
      std::memcpy(static_cast<void *>(to + x), from, ::DEEP);
  for (Whole x = 0; x < count; ++x) {
    all &= to[x].alpha;
    any |= to[x].alpha;
  }
  return {all, any};
}

struct Work {
  const Byte *rgba = nullptr;
  CONVERT::Way way;
  Vector<PICTURE::Tile> table;
  Vector<Byte> clear;
};

auto taken(Work &work, Whole tile) -> Flag {
  const auto &[seen, from, right, down] = work.way;
  const PICTURE::Cell at = PICTURE::corner(seen, tile);
  const Whole wide = std::min(SIDE, seen.w - Whole(at.x));
  const Whole deep = std::min(SIDE, seen.h - Whole(at.y));
  auto made = std::make_shared<Pixels>();
  Whole all = PALETTE::WHOLE, any = 0;
  for (Whole y = 0; y < deep; ++y) {
    const Integer first = from + (at.y + Integer(y)) * down + at.x * right;
    const auto [every, some] = ::row(
      work.rgba + first * Integer(::DEEP), right, wide,
      made->data() + y * SIDE);
    all &= every;
    any |= some;
  }
  if (all != PALETTE::WHOLE)
    std::ranges::replace_if(
      *made, [](const Colour &one) { return one.alpha == 0; }, Colour{});
  if (any != 0) work.table[tile] = std::move(made);
  return all != PALETTE::WHOLE;
}

}  // namespace

auto PHOTO::CONVERT::cut(
  const Byte *rgba, PICTURE::Size stored, Whole turn, const Share &share)
  -> Cut {
  Work work{rgba, way(stored, turn), {}, {}};
  const PICTURE::Size seen = work.way.seen;
  const Whole across = PICTURE::across(seen), tiles = PICTURE::tiles(seen);
  const Whole rows = across == 0 ? 0 : tiles / across;
  work.table.resize(tiles);
  work.clear.resize(rows);
  const Flag made = share(rows, [&](Whole part) {
    for (Whole each = 0; each < across; ++each)
      if (::taken(work, part * across + each)) work.clear[part] = 1;
    return true;
  });
  if (!made) return {{seen, nullptr}, true};
  const Flag bare = std::ranges::none_of(
    work.table, [](const PICTURE::Tile &one) { return Flag(one); });
  using Table = const Vector<PICTURE::Tile>;
  return {
    {seen, bare ? nullptr : std::make_shared<Table>(std::move(work.table))},
    std::ranges::contains(work.clear, Byte(1))};
}
