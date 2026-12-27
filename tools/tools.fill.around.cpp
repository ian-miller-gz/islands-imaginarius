// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "tools.fill.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr Integer WIDE = Integer(SIDE), ROW = 3;

auto differing(Colour one, Colour other) -> Float {
  const auto apart = [&](Channel mine, Channel its) {
    return std::abs(Integer(mine) * one.alpha - Integer(its) * other.alpha);
  };
  const Integer most = std::max(
    {apart(one.red, other.red), apart(one.green, other.green),
     apart(one.blue, other.blue)});
  const Float alpha = std::abs(Float(one.alpha) - Float(other.alpha));
  return std::max(Float(most) / Float(PALETTE::WHOLE), alpha);
}

}  // namespace

auto PHOTO::TOOLS::FILL::Around::at(Integer x, Integer y) -> Float {
  const auto [left, top] = corner(size, tile);
  const Whole other = seat(size, {left + x, top + y});
  if (other == NONE) return 0.0f;
  const Integer down = y + ::WIDE, over = x + ::WIDE;
  const Whole slot = Whole(down / ::WIDE * ::ROW + over / ::WIDE);
  if (!known[slot]) tiles[slot] = read(other);
  known[slot] = true;
  const Whole place = Whole(down % ::WIDE * ::WIDE + over % ::WIDE);
  const Colour one = tiles[slot] ? (*tiles[slot])[place] : Colour{};
  return ::differing(one, pressed);
}
