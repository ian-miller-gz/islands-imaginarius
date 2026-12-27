// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "recipe.reader.internal.hpp"

namespace {
using namespace PHOTO;
using RECIPE::Lanes;
using RECIPE::Reader;

constexpr Whole SETS = 16, WAYS = 4;

auto kept(Reader &from, Whole coarser, Whole tile, Whole wide)
  -> const Lanes & {
  const Whole set = (tile % wide + 5 * (tile / wide) + 7 * coarser) % ::SETS;
  Reader::Held *first = &from.held[set * ::WAYS];
  Whole at = 0;
  while (at < ::WAYS &&
         (first[at].tile != tile || first[at].coarser != coarser))
    ++at;
  if (at == 0) return *first->lanes;
  const Whole last = std::min(at, ::WAYS - 1);
  std::rotate(first, first + last, first + last + 1);
  if (at < ::WAYS) return *first->lanes;
  if (first->lanes == nullptr) first->lanes = std::make_unique<Lanes>();
  from.fetch(coarser, tile, *first->lanes);
  first->coarser = coarser;
  first->tile = tile;
  return *first->lanes;
}

static_assert(::SETS * ::WAYS == std::tuple_size_v<decltype(Reader::held)>);

auto inside(Integer at, Whole side) -> Whole {
  return Whole(std::clamp<Integer>(at, 0, Integer(side) - 1));
}

auto ended(Integer x, Integer end, Whole wide) -> Integer {
  constexpr Integer SIDE = PICTURE::SIDE;
  const Integer edge = Integer(wide);
  if (x < 0) return std::min<Integer>(end, 0);
  if (x >= edge) return end;
  return std::min({end, edge, (x / SIDE + 1) * SIDE});
}

void row(
  Reader &from, Whole coarser, PICTURE::Cell cell, Integer end, Whole at,
  RECIPE::Field &to) {
  const Whole wide = RECIPE::halved(from.place.size, coarser).w;
  while (cell.x < end) {
    const RECIPE::Lane *lane = &RECIPE::pixel(from, coarser, cell.x, cell.y);
    const Whole step = cell.x >= 0 && cell.x < Integer(wide) ? 1 : 0;
    const Integer last = ::ended(cell.x, end, wide);
    for (; cell.x < last; ++cell.x, ++at, lane += step) {
      to.red[at] = (*lane)[0];
      to.green[at] = (*lane)[1];
      to.blue[at] = (*lane)[2];
      to.alpha[at] = (*lane)[3];
    }
  }
}

}  // namespace

auto PHOTO::RECIPE::halved(PICTURE::Size size, Whole coarser) -> PICTURE::Size {
  const Whole more = (Whole{1} << coarser) - 1;
  return {(size.w + more) >> coarser, (size.h + more) >> coarser};
}

auto PHOTO::RECIPE::pixel(Reader &from, Whole coarser, Integer x, Integer y)
  -> const Lane & {
  constexpr Whole SIDE = PICTURE::SIDE;
  const PICTURE::Size size = halved(from.place.size, coarser);
  const Whole wide = ::inside(x, size.w), deep = ::inside(y, size.h);
  const Whole across = PICTURE::across(size);
  const Whole tile = deep / SIDE * across + wide / SIDE;
  return ::kept(from, coarser, tile, across)[deep % SIDE * SIDE + wide % SIDE];
}

void PHOTO::RECIPE::read(
  Reader &from, Whole coarser, const PICTURE::Window &window, Field &to) {
  const Whole count = Whole(std::max<Integer>(window.to.x - window.from.x, 0)) *
                      Whole(std::max<Integer>(window.to.y - window.from.y, 0));
  to.window = window;
  to.level = from.place.level + coarser;
  for (auto *plane : {&to.red, &to.green, &to.blue, &to.alpha})
    plane->assign(count, 0.0f);
  const Whole wide = Whole(std::max<Integer>(window.to.x - window.from.x, 0));
  Whole at = 0;
  for (Integer y = window.from.y; y < window.to.y; ++y, at += wide)
    ::row(from, coarser, {window.from.x, y}, window.to.x, at, to);
}
