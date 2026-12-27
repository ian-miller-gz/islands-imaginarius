// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <utility>

#include "../cartridge.hpp"
#include "picture.cover.internal.hpp"
#include "picture.target.hpp"
#include "picture.tiles.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr Whole FULL = PALETTE::WHOLE;
constexpr Whole MOST = FULL * FULL;

auto near(Whole value, Whole by) -> Channel {
  return Channel((value + by / 2) / by);
}

auto between(Colour from, Colour to, Whole part, Flag kept) -> Colour {
  if (part == 0) return from;
  const Whole one = Whole(from.alpha) * (::MOST - part);
  const Whole other = Whole(to.alpha) * part, both = one + other;
  if (kept && (from.alpha == 0 || both == 0)) return from;
  const Channel alpha = kept ? from.alpha : ::near(both, ::MOST);
  if (alpha == 0) return {};
  if (part == ::MOST) return {to.red, to.green, to.blue, alpha};
  const auto mixed = [&](Whole a, Whole b) {
    return ::near(a * one + b * other, both);
  };
  return {
    mixed(from.red, to.red), mixed(from.green, to.green),
    mixed(from.blue, to.blue), alpha};
}

auto pixels(const Tile &tile) -> const Pixels & {
  static const Pixels clear{};
  return tile ? *tile : clear;
}

}  // namespace

auto PHOTO::PICTURE::mixed(
  const Picture &picture, Whole tile, const Tile &made, const Shade &by)
  -> Tile {
  const Tile from = target(picture, tile);
  const Shade held = weight(picture, tile);
  if (!by || !held || made == from) return from;
  const Flag kept =
    picture.face == BODY && layer(picture, picture.aimed).facts.clear;
  const Tile cut = PICTURE::cut(made, picture.size, tile);
  if (by == whole() && held == whole() && !kept) return cut;
  const Pixels &old = ::pixels(from), &next = ::pixels(cut);
  const Cells &one = *by, &other = *held;
  auto mixed = std::make_shared<Pixels>();
  Flag changed = false;
  for (Whole at = 0; at < mixed->size(); ++at) {
    (*mixed)[at] =
      ::between(old[at], next[at], Whole(one[at]) * other[at], kept);
    changed = changed || (*mixed)[at] != old[at];
  }
  return changed ? shared(std::move(mixed)) : from;
}
