// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../tools.hpp"
#include "../views.property.hpp"
#include "type.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::PICTURE;
using RECIPE::VECTOR::with;

constexpr STRING::Hot NUMBERS[] = {"size", "align", "leading", "tracking"};
constexpr STRING::Hot FILL = "fill";
constexpr Whole PARTS = 4;

auto rule(const Picture &picture) -> const Rule & {
  return PICTURE::layer(picture, picture.aimed).rule;
}

auto suited(const Picture &picture) -> Flag {
  const Layer &layer = PICTURE::layer(picture, picture.aimed);
  return layer.form == PICTURE::TYPE && layer.rule &&
         TYPING::act().document == 0;
}

auto got(const Picture &picture) -> SHEET::Values {
  const Recipe &recipe = *::rule(picture);
  const auto [red, green, blue, alpha] = RECIPE::VECTOR::colour(recipe, ::FILL);
  const auto told = [&](STRING::Hot id) {
    return RECIPE::VECTOR::number(recipe, id);
  };
  return {told("size"), told("align"),   Float(red),
          Float(green), Float(blue),     Float(alpha),
          told("leading"), told("tracking")};
}

auto made(const Picture &picture, const SHEET::Values &values) -> Edit {
  const SHEET::Sheet &sheet = TYPING::sheet(false);
  Rule rule = ::rule(picture);
  for (const STRING::Hot id : ::NUMBERS)
    rule = with(rule, id, {SHEET::told(sheet, values, id)});
  const auto from =
    values.begin() +
    Integer(SHEET::place(sheet, SHEET::find(sheet, ::FILL), 0, values));
  rule = with(rule, ::FILL, {from, from + Integer(::PARTS)});
  return PICTURE::edit(
    STACKED, picture,
    TOOLS::VECTOR::remade(picture, rule, WORK::CREW::share(0.0f)),
    "act.type.changed");
}

const Flag filed = PROPERTY::offer(
  PROPERTY::Case{
    .name = "type",
    .rank = 31,
    .suits = ::suited,
    .head =
      [](const Picture &picture) {
        return PROPERTY::Head{
          PICTURE::layer(picture, picture.aimed).facts.name, "mark.type"};
      },
    .sheet =
      [](const Picture &) -> const SHEET::Sheet * {
        return &TYPING::sheet(false);
      },
    .got = ::got,
    .made = ::made});

}  // namespace
