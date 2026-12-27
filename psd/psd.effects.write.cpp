// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include "psd.effects.hpp"
#include "psd.terms.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;
using EFFECTS::Effect, PICTURE::Recipe;

constexpr STRING::Hot PART = "#Prc";
constexpr Whole TITLES = 2;
constexpr double FULL = 100, HALF = 50, END = 255;

struct Laid {
  Bytes bytes;
  Whole count = 0;
};
auto next(Laid &laid) -> Bytes & { return ++laid.count, laid.bytes; }

void contoured(Bytes &out) {
  nested(out, "TrnS", "ShpC", 2);
  line(out, "Nm  ", "Linear");
  list(out, "Crv ", 2);
  for (const double end : {0.0, END}) {
    item(out, "CrPt", 2);
    real(out, "Hrzn", end);
    real(out, "Vrtc", end);
  }
}

void coloured(Bytes &out, const Recipe &recipe) {
  const Numbers all{RECIPE::row(recipe.name), recipe.values};
  Whole at = EFFECTS::coloured(all);
  nested(out, "Clr ", "RGBC", std::size(EFFECTS::LANES));
  for (const STRING::Hot lane : EFFECTS::LANES)
    real(out, lane, double(all.values[at++]));
}

void softened(Laid &laid, std::string_view term) {
  if (term == "OrGl") {
    word(::next(laid), "GlwT", "BETE", "SfBL");
    measure(::next(laid), "ShdN", ::PART, 0);
    measure(::next(laid), "Inpr", ::PART, ::HALF);
  } else {
    tick(::next(laid), "uglg", false);
  }
  if (term == "DrSh") tick(::next(laid), "layerConceals", true);
  measure(::next(laid), "Nose", ::PART, 0);
  tick(::next(laid), "AntA", false);
  ::contoured(::next(laid));
}

void effected(Bytes &out, const Effect &effect, const Recipe &recipe) {
  Laid laid;
  tick(::next(laid), "enab", RECIPE::told(recipe, "shown") > 0);
  for (const STRING::Hot key : {"present", "showInDialog"})
    tick(::next(laid), key, true);
  const auto mode = std::min<Whole>(
    Whole(RECIPE::told(recipe, "mode")), EFFECTS::modes().size() - 1);
  word(::next(laid), "Md  ", "BlnM", EFFECTS::modes()[mode]);
  ::coloured(::next(laid), recipe);
  measure(::next(laid), "Opct", ::PART, RECIPE::told(recipe, "opacity"));
  for (const auto &[field, term, unit] : effect.measures)
    measure(::next(laid), term, unit, RECIPE::told(recipe, field));
  const std::string_view term = effect.term;
  if (term == "FrFX") {
    const auto side = Whole(RECIPE::told(recipe, "position"));
    word(::next(laid), "Styl", "FStl", EFFECTS::SIDES[side]);
    word(::next(laid), "PntT", "FrFl", "SClr");
  } else if (term != "SoFi") {
    ::softened(laid, term);
  }
  nested(out, effect.term, effect.term, laid.count);
  put(out, laid.bytes);
}

}  // namespace

auto PHOTO::PSD::EFFECTS::told(const Vector<PICTURE::Rule> &effects) -> Block {
  Laid laid;
  measure(laid.bytes, "Scl ", ::PART, ::FULL);
  tick(laid.bytes, "masterFXSwitch", true);
  for (const Effect &effect : all())
    if (const auto rule = RECIPE::STYLE::found(effects, effect.recipe); rule)
      ::effected(::next(laid), effect, *rule);
  Block block{.key = "lfx2", .body = {}};
  put(block.body, 0, 4);
  begin(block.body, ::TITLES + laid.count);
  put(block.body, laid.bytes);
  return block;
}
