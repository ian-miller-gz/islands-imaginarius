// SPDX-License-Identifier: AGPL-3.0-or-later
#include "psd.rule.hpp"
#include "psd.terms.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;

struct Slider {
  STRING::Hot field = "", term = "";
};
constexpr Slider SLIDERS[] = {{"reds", "Rd  "},   {"yellows", "Yllw"},
                              {"greens", "Grn "}, {"cyans", "Cyn "},
                              {"blues", "Bl  "},  {"magentas", "Mgnt"}};
constexpr STRING::Hot TINT = "tintColor", LANES[] = {"Rd  ", "Grn ", "Bl  "};

auto coloured(const Numbers &all) -> Whole {
  const SHEET::Sheet &sheet = all.row->sheet;
  return SHEET::place(sheet, SHEET::find(sheet, "colour"), 0, all.values);
}

auto told(const PICTURE::Recipe &recipe) -> Vector<Block> {
  Block block{.key = "blwh", .body = {}};
  begin(block.body, std::size(::SLIDERS) + 2);
  for (const auto &[field, term] : ::SLIDERS)
    number(block.body, term, PSD::told(recipe, field));
  tick(block.body, "useTint", PSD::told(recipe, "tint") != 0);
  nested(block.body, ::TINT, "RGBC", std::size(::LANES));
  const Numbers all{RECIPE::row(recipe.name), recipe.values};
  Whole at = ::coloured(all);
  for (const STRING::Hot lane : ::LANES)
    real(block.body, lane, double(all.values[at++]));
  return {block};
}

auto made(Body body) -> Taken {
  const Terms terms = PSD::terms(body);
  Numbers all = numbers("grey");
  if (terms.empty() || all.row == nullptr) return {};
  for (const auto &[field, term] : ::SLIDERS)
    set(all, field, Float(number(terms, term)));
  set(all, "tint", Float(number(terms, "useTint")));
  Whole at = ::coloured(all);
  for (const STRING::Hot lane : ::LANES) {
    const String path = String(::TINT) + "/" + lane;
    if (terms.contains(path)) all.values[at] = Float(number(terms, path));
    ++at;
  }
  return {made(std::move(all))};
}

const Flag filed = offer({"grey", "blwh", ::told, ::made});

}  // namespace
