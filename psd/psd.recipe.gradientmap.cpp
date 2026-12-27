// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "psd.recipe.gradientmap.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;

using namespace PHOTO::PSD::GRADIENT;

constexpr STRING::Hot NAME = "Custom";
constexpr std::int64_t GRAIN = 2048;

void put(Bytes &out, Float value, Float by, Whole count) {
  PSD::put(out, std::llround(value * by), count);
}

void ended(Bytes &out) {
  for (const std::int64_t one : {2, 4096, 32, 0}) PSD::put(out, one, 2);
  PSD::put(out, 0, 4);
  PSD::put(out, 1, 2);
  PSD::put(out, 0, 2);
  PSD::put(out, GRAIN, 4);
  PSD::put(out, 3, 2);
  PSD::put(out, 0, 8);
  PSD::put(out, -1, 8);
  PSD::put(out, 0, 2);
}

auto told(const PICTURE::Recipe &recipe) -> Vector<Block> {
  const Numbers all{RECIPE::row(recipe.name), recipe.values};
  const auto [stops, veils] = RECIPE::STOPS::ramp(all.values, placed(all));
  Block block{.key = "grdm", .body = {}};
  Bytes &out = block.body;
  PSD::put(out, 1, 2);
  PSD::put(out, PSD::told(recipe, "reverse"), 1);
  PSD::put(out, PSD::told(recipe, "dither"), 1);
  wide(out, NAME);
  PSD::put(out, std::int64_t(stops.size()), 2);
  for (const auto &[place, colour] : stops) {
    ::put(out, place, WAY, 4);
    PSD::put(out, MIDDLE, 4);
    PSD::put(out, 0, 2);
    for (const Float one : {colour.red, colour.green, colour.blue, 0.0f})
      ::put(out, one, DEEP, 2);
    PSD::put(out, 0, 2);
  }
  PSD::put(out, std::int64_t(veils.size()), 2);
  for (const auto &[place, opacity] : veils) {
    ::put(out, place, WAY, 4);
    PSD::put(out, MIDDLE, 4);
    ::put(out, opacity, GRADIENT::VEIL, 2);
  }
  ::ended(out);
  return {block};
}

const Flag filed = offer({"gradientmap", "grdm", ::told, GRADIENT::made});

}  // namespace

auto PHOTO::PSD::GRADIENT::placed(const Numbers &all) -> Whole {
  const SHEET::Sheet &sheet = all.row->sheet;
  return SHEET::place(sheet, SHEET::find(sheet, "colours"), 0, all.values);
}
