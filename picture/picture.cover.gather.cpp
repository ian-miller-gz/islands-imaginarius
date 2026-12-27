// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <utility>

#include "../cartridge.hpp"
#include "picture.cover.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr Integer STEP = SIDE;

void copied(const Cells &source, Size inside, Cell by, Cells &made) {
  const Integer west = std::max<Integer>(by.x, 0);
  const Integer east = std::min(::STEP, by.x + Integer(inside.w));
  const Integer north = std::max<Integer>(by.y, 0);
  const Integer south = std::min(::STEP, by.y + Integer(inside.h));
  if (east <= west) return;
  for (Integer y = north; y < south; ++y)
    std::copy_n(
      source.begin() + (y - by.y) * ::STEP + west - by.x, east - west,
      made.begin() + y * ::STEP + west);
}

auto gathered(const Cover &cover, Cell from) -> Shade {
  const Whole place = seat(cover.size, from);
  if (
    place != NONE && from.x % ::STEP == 0 && from.y % ::STEP == 0 &&
    room(cover.size, place) == Size{SIDE, SIDE})
    return shade(cover, place);
  auto made = std::make_shared<Cells>();
  made->fill(cover.rest);
  const Window window{from, {from.x + ::STEP, from.y + ::STEP}};
  for (const Whole tile : met(cover.size, window)) {
    const Cell lies = corner(cover.size, tile);
    ::copied(
      cells(shade(cover, tile)), room(cover.size, tile),
      {lies.x - from.x, lies.y - from.y}, *made);
  }
  return made;
}

}  // namespace

auto PHOTO::PICTURE::room(Size size, Whole tile) -> Size {
  const Cell at = corner(size, tile);
  return {
    std::min(SIDE, size.w - Whole(at.x)), std::min(SIDE, size.h - Whole(at.y))};
}

auto PHOTO::PICTURE::shifted(
  const Cover &cover, Integer x, Integer y, Size size) -> Cover {
  return covered(size, cover.rest, [&](Whole tile) {
    const Cell at = corner(size, tile);
    return settled(::gathered(cover, {at.x - x, at.y - y}), room(size, tile));
  });
}

auto PHOTO::PICTURE::regathered(
  const Cover &cover, Cell from, Whole across, Whole tile) -> Shade {
  const Cell lies = corner({across * SIDE, SIDE}, tile);
  return settled(
    ::gathered(cover, {from.x + lies.x, from.y + lies.y}), {SIDE, SIDE});
}
