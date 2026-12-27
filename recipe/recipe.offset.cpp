// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <cmath>

#include "recipe.swept.hpp"

namespace {
using namespace PHOTO;
using RECIPE::Field;
using RECIPE::Lane;
using RECIPE::Reader;

enum Edge { TRANSPARENT, REPEAT, WRAP };

struct Shift {
  Integer whole = 0;
  Float part = 0;
};

auto shift(Float by, Whole level) -> Shift {
  const Float back = -std::round(by) / Float(Whole{1} << level);
  const Float whole = std::floor(back);
  return {Integer(whole), back - whole};
}

auto seen(Reader &from, Edge edge, Integer x, Integer y) -> Lane {
  const Integer w = Integer(from.place.size.w), h = Integer(from.place.size.h);
  const Flag inside = x >= 0 && y >= 0 && x < w && y < h;
  if (edge == ::TRANSPARENT && !inside) return Lane{};
  if (edge != ::WRAP) return RECIPE::pixel(from, x, y);
  return RECIPE::pixel(
    from, x - PICTURE::floored(x, w) * w, y - PICTURE::floored(y, h) * h);
}

struct Act {
  Shift across, down;
  Edge edge = WRAP;
};

auto sampled(Reader &from, const Act &act, Integer x, Integer y) -> Lane {
  const Integer wide = x + act.across.whole, deep = y + act.down.whole;
  if (act.across.part == 0.0f && act.down.part == 0.0f)
    return ::seen(from, act.edge, wide, deep);
  const auto row = [&](Integer at) {
    const Lane west = ::seen(from, act.edge, wide, at);
    const Lane east = ::seen(from, act.edge, wide + 1, at);
    return west + (east - west) * act.across.part;
  };
  const Lane north = row(deep), south = row(deep + 1);
  return north + (south - north) * act.down.part;
}

auto gather(const PICTURE::Recipe &recipe, const RECIPE::Place &place)
  -> RECIPE::Gather {
  const Act act = {
    ::shift(RECIPE::told(recipe, "across"), place.level),
    ::shift(RECIPE::told(recipe, "down"), place.level),
    Edge(Whole(RECIPE::told(recipe, "edge")))};
  return [act](Reader &from, Field &to) {
    RECIPE::swept(
      to, [&](Integer x, Integer y) { return ::sampled(from, act, x, y); });
  };
}

constexpr Float FAR = 16384;

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "offset",
      .title = "offset.title",
      .fields =
        {{.id = "across", .least = -::FAR, .most = ::FAR, .resting = 0},
         {.id = "down", .least = -::FAR, .most = ::FAR, .resting = 0},
         {.id = "edge",
          .kind = SHEET::CHOICE,
          .resting = ::WRAP,
          .words = {"transparent", "repeat", "wrap"}}}},
   .use = RECIPE::SPREAD,
   .menu = "filter.other",
   .rank = 40,
   .gather = ::gather});

}  // namespace
