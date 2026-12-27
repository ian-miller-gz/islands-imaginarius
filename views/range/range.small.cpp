// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "range.small.hpp"

#include <algorithm>

#include "../../session.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Cell;
using PICTURE::Size;
using RANGE::small;

constexpr Whole MOST = 512;
constexpr Whole BYTES = 4;

auto level(Size size) -> Whole {
  Whole made = 0;
  while (made < COMPOSITE::HALVES && std::max(size.w, size.h) > ::MOST << made)
    ++made;
  return made;
}

void drawn(const PICTURE::Cover &cover) {
  const Size size = cover.size;
  small().rows.assign(size.w * size.h * ::BYTES, Byte(PHOTO::PALETTE::WHOLE));
  for (Whole tile = 0; tile < PICTURE::tiles(size); ++tile) {
    const Cell from = PICTURE::corner(size, tile);
    const PICTURE::Shade shade = PICTURE::shade(cover, tile);
    const Whole west = Whole(from.x), north = Whole(from.y);
    const Whole wide = std::min(size.w - west, PICTURE::SIDE);
    const Whole high = std::min(size.h - north, PICTURE::SIDE);
    for (Whole at = 0; at < wide * high; ++at) {
      const Whole x = at % wide, y = at / wide;
      const Byte grey = Byte(shade ? (*shade)[y * PICTURE::SIDE + x] : 0);
      Byte *to = &small().rows[((north + y) * size.w + west + x) * ::BYTES];
      std::fill_n(to, ::BYTES - 1, grey);
    }
  }
  small().owes = true;
}

void seen(const PICTURE::Picture &picture) {
  const Size size = picture.size;
  const auto read = COMPOSITE::reader(picture, true);
  small().rows.assign(size.w * size.h * ::BYTES, Byte(PHOTO::PALETTE::WHOLE));
  for (Whole tile = 0; tile < PICTURE::tiles(size); ++tile) {
    const Cell from = PICTURE::corner(size, tile);
    const Whole west = Whole(from.x), north = Whole(from.y);
    const Whole wide = std::min(size.w - west, PICTURE::SIDE);
    const Whole high = std::min(size.h - north, PICTURE::SIDE);
    const PICTURE::Tile pixels = read(tile);
    for (Whole at = 0; pixels && at < wide * high; ++at) {
      const Whole x = at % wide, y = at / wide;
      const auto &[r, g, b, a] = (*pixels)[y * PICTURE::SIDE + x];
      Byte *to = &small().rows[((north + y) * size.w + west + x) * ::BYTES];
      to[0] = r, to[1] = g, to[2] = b, to[3] = a;
    }
  }
  small().owes = true;
}

}  // namespace

auto PHOTO::VIEWS::RANGE::small() -> Small & {
  static Small one;
  return one;
}

auto PHOTO::VIEWS::RANGE::followed() -> Flag {
  const Whole document = trial().document;
  RANGE::Small &now = small();
  if (now.number != trial().number) now = {.number = trial().number};
  if (!now.picture.layers.empty()) return true;
  now.level = ::level(SESSION::DOCUMENTS::GET::picture(document).size);
  const auto *levels = SURFACE::followed(document, now.level);
  if (levels == nullptr) return false;
  now.picture = levels->pictures[now.level];
  return true;
}

void PHOTO::VIEWS::RANGE::reduce(const LIKE::Rule &rule) {
  Small &now = small();
  const Flag chosen = trial().chosen;
  if (now.stands && now.made == rule && now.chosen == chosen) return;
  const PICTURE::Picture &picture = now.picture;
  now.made = rule;
  now.chosen = chosen;
  now.stands = true;
  if (!chosen) return ::seen(picture);
  const WORK::Share &share = WORK::CREW::share(0.0f);
  PICTURE::Cover cover = LIKE::covered(picture, rule, share);
  if (picture.selection) cover = PICTURE::both(cover, *picture.selection);
  ::drawn(cover);
}
