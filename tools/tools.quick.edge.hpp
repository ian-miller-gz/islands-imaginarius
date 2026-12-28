// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <algorithm>
#include <array>

#include "tools.quick.internal.hpp"

namespace PHOTO::TOOLS::QUICK::EDGE {

constexpr Wide PART = PICTURE::SIDE;
constexpr Wide AIR = 10;
constexpr Wide WIDE = PART + 2 * AIR;
constexpr Whole ALL = Whole(WIDE * WIDE);

enum Side : Byte { OUT, IN, OPEN };
using Sides = std::array<Byte, ALL>;
using Inks = std::array<PICTURE::Colour, ALL>;

void settle(Sides &sides, const Inks &inks);

template <class Held>
struct Around {
  std::array<Held, 9> held{};
  PICTURE::Size size;
  PICTURE::Cell from;
  auto place(PICTURE::Cell at) const -> std::pair<Whole, Whole> {
    const Wide x = std::clamp<Wide>(at.x, 0, Wide(size.w) - 1);
    const Wide y = std::clamp<Wide>(at.y, 0, Wide(size.h) - 1);
    const Wide over = x - from.x, down = y - from.y;
    return {
      Whole(down / PART * 3 + over / PART),
      Whole(down % PART * PART + over % PART)};
  }
};

template <class Held>
auto around(PICTURE::Size size, Whole tile, auto &&read) -> Around<Held> {
  const auto [x, y] = PICTURE::corner(size, tile);
  Around<Held> made{.size = size, .from = {x - PART, y - PART}};
  for (Wide one = 0; one < 9; ++one) {
    const Whole near = PICTURE::seat(
      size, {made.from.x + one % 3 * PART, made.from.y + one / 3 * PART});
    if (near != PHOTO::NONE) made.held[Whole(one)] = read(near);
  }
  return made;
}

}  // namespace PHOTO::TOOLS::QUICK::EDGE
