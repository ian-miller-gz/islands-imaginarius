// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "psd.rule.hpp"
#include "psd.terms.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;

constexpr STRING::Hot KEY = "SoCo", COLOUR = "Clr ";
constexpr STRING::Hot LANES[] = {"Rd  ", "Grn ", "Bl  "};

auto told(const PICTURE::Recipe &recipe) -> Vector<Block> {
  Block block{.key = ::KEY, .body = {}};
  begin(block.body, 1);
  nested(block.body, ::COLOUR, "RGBC", std::size(::LANES));
  Whole at = 0;
  for (const STRING::Hot lane : ::LANES)
    real(block.body, lane, double(recipe.values[at++]));
  return {block};
}

auto made(Body body) -> Taken {
  const Terms terms = PSD::terms(body);
  Numbers all = numbers(RECIPE::FILLS::SOLID);
  if (all.row == nullptr) return {};
  Whole at = 0;
  for (const STRING::Hot lane : ::LANES) {
    const String path = String(::COLOUR) + "/" + lane;
    if (!terms.contains(path)) return {};
    all.values[at++] = std::round(Float(number(terms, path)));
  }
  all.values = SHEET::held(all.row->sheet, std::move(all.values));
  return {PSD::made(std::move(all))};
}

const Flag filed = offer({RECIPE::FILLS::SOLID, ::KEY, ::told, ::made});

}  // namespace
