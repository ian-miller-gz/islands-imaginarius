// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <memory>

#include "tools.quick.edge.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::TOOLS::QUICK::EDGE;
using TOOLS::QUICK::Reader;

struct Laid {
  std::unique_ptr<Sides> sides;
  Flag whole = false;
};

auto cell(Cell corner, Integer at) -> Cell {
  return {corner.x - AIR + at % WIDE, corner.y - AIR + at / WIDE};
}

auto laid(const Mask &coarse, Cell corner) -> Laid {
  const Whole half = seat(coarse.size, {corner.x / 2, corner.y / 2});
  const auto near = ::around<Rows>(
    coarse.size, half, [&](Whole tile) { return rows(coarse, tile); });
  if (std::ranges::all_of(
        near.held, [](const Rows &one) { return one == Rows{}; }))
    return {};
  Laid made{std::make_unique<Sides>()};
  Whole sum = 0;
  for (Integer at = 0; at < Integer(ALL); ++at) {
    const auto [x, y] = ::cell(corner, at);
    const auto [tile, bit] = near.place({floored(x, 2), floored(y, 2)});
    const Row row = near.held[tile][bit / SIDE];
    (*made.sides)[Whole(at)] = Byte(row >> bit % SIDE & 1);
    sum += (*made.sides)[Whole(at)];
  }
  if (sum == 0 || sum == ALL) return {nullptr, sum != 0};
  return made;
}

auto settled(Laid &one, Size size, const Reader &reader, Whole tile) -> Rows {
  if (!one.sides) return one.whole ? inside(size, tile) : Rows{};
  const auto near = ::around<Tile>(size, tile, reader);
  Inks inks;
  for (Integer at = 0; at < Integer(ALL); ++at) {
    const auto [from, bit] = near.place(::cell(corner(size, tile), at));
    inks[Whole(at)] = near.held[from] ? (*near.held[from])[bit] : Colour{};
  }
  settle(*one.sides, inks);
  Rows made{};
  for (Integer at = 0; at < PART * PART; ++at) {
    const Integer x = at % PART, y = at / PART;
    const Byte in = (*one.sides)[Whole((y + AIR) * WIDE + x + AIR)];
    made[Whole(y)] |= Row(in) << Whole(x);
  }
  return made;
}

}  // namespace

auto PHOTO::TOOLS::QUICK::refined(
  const Mask &coarse, Size size, const Reader &reader, const WORK::Share &share)
  -> Mask {
  Vector<Rows> made(tiles(size));
  static_cast<void>(share(made.size(), [&](Whole tile) {
    Laid one = ::laid(coarse, corner(size, tile));
    made[tile] = ::settled(one, size, reader, tile);
    return true;
  }));
  Mask mask{size, {}};
  for (Whole tile = 0; tile < made.size(); ++tile) put(mask, tile, made[tile]);
  return mask;
}
