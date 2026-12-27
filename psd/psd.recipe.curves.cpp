// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "psd.rule.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;

using RECIPE::CURVE::Knots;

constexpr Whole PAGES = 4, MOST = 19, TABLE = 256, STEP = 17;
constexpr Whole SEVERAL = 4;
constexpr Float FULL = 255;

auto place(const Numbers &all, Whole page) -> Whole {
  const SHEET::Sheet &sheet = all.row->sheet;
  return SHEET::place(sheet, SHEET::find(sheet, "graph"), page, all.values);
}

void put(Bytes &out, const Knots &knots) {
  const Whole count = std::min(knots.size(), MOST);
  PSD::put(out, std::int64_t(count), 2);
  for (Whole at = 0; at < count; ++at) {
    PSD::put(out, std::llround(knots[at].out), 2);
    PSD::put(out, std::llround(knots[at].in), 2);
  }
}

auto told(const PICTURE::Recipe &recipe) -> Vector<Block> {
  const Numbers all{RECIPE::row(recipe.name), recipe.values};
  Block block{.key = "curv", .body = {}};
  PSD::put(block.body, 0, 1);
  PSD::put(block.body, 1, 2);
  PSD::put(block.body, (1 << PAGES) - 1, 4);
  Bytes again;
  PSD::put(again, "Crv ");
  PSD::put(again, std::int64_t(SEVERAL), 2);
  PSD::put(again, std::int64_t(PAGES), 4);
  for (Whole page = 0; page < PAGES; ++page) {
    const Knots knots = RECIPE::CURVE::knots(all.values, ::place(all, page));
    ::put(block.body, knots);
    PSD::put(again, std::int64_t(page), 2);
    ::put(again, knots);
  }
  PSD::put(block.body, again);
  return {block};
}

auto knots(Body &body, Flag drawn) -> Knots {
  Knots made;
  if (drawn) {
    Body table = part(body, TABLE);
    for (Whole at = 0; at < TABLE; ++at)
      if (const Float out = Float(whole(table, 1)); at % STEP == 0)
        made.push_back({Float(at), out});
    return made;
  }
  const Whole count = whole(body, 2);
  for (Whole at = 0; at < count && body.good; ++at) {
    const Float out = Float(whole(body, 2)), in = Float(whole(body, 2));
    made.push_back({std::min(in, FULL), std::min(out, FULL)});
  }
  return made;
}

auto made(Body body) -> Taken {
  const Flag drawn = whole(body, 1) != 0;
  const Whole version = whole(body, 2), stated = whole(body, 4);
  const Whole marks =
    version == SEVERAL ? (Whole{1} << std::min(stated, PAGES)) - 1 : stated;
  Numbers all = numbers("curves");
  if (all.row == nullptr) return {};
  for (Whole page = 0; page < PAGES; ++page) {
    if ((marks >> page & 1) == 0) continue;
    const Knots knots = ::knots(body, drawn);
    if (!body.good) return {};
    if (knots.size() > 1)
      RECIPE::CURVE::put(all.values, ::place(all, page), knots);
  }
  return {made(std::move(all)), drawn};
}

void greyed(Numbers &all) {
  const Knots own = RECIPE::CURVE::knots(all.values, ::place(all, 1));
  for (Whole page = 2; page < PAGES; ++page)
    RECIPE::CURVE::put(all.values, ::place(all, page), own);
}

const Flag filed = offer({"curves", "curv", ::told, ::made, ::greyed});

}  // namespace
