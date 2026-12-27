// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recipe.read.hpp"

namespace {
using namespace PHOTO;

auto placed(const PICTURE::Recipe &recipe, STRING::Hot field) -> Whole {
  const RECIPE::Row *row = RECIPE::row(recipe.name);
  if (row == nullptr) return NONE;
  const SHEET::Sheet &sheet = row->sheet;
  return SHEET::place(sheet, SHEET::find(sheet, field), 0, recipe.values);
}

constexpr Float HUNDRED = 100.0f, FULL = 255.0f;

}  // namespace

auto PHOTO::RECIPE::READ::colour(
  const PICTURE::Recipe &recipe, STRING::Hot field) -> TONE::Three {
  const Whole at = ::placed(recipe, field);
  if (at >= recipe.values.size() || recipe.values.size() - at < 3) return {};
  const Float *from = &recipe.values[at];
  return {from[0] / ::FULL, from[1] / ::FULL, from[2] / ::FULL};
}

auto PHOTO::RECIPE::READ::ramp(const PICTURE::Recipe &recipe, STRING::Hot field)
  -> STOPS::Ramp {
  return STOPS::ramp(recipe.values, ::placed(recipe, field));
}

auto PHOTO::RECIPE::READ::three(const PICTURE::Recipe &recipe, Whole page)
  -> TONE::Three {
  return {
    part(recipe, "red", page), part(recipe, "green", page),
    part(recipe, "blue", page)};
}

auto PHOTO::RECIPE::READ::part(
  const PICTURE::Recipe &recipe, STRING::Hot field, Whole page) -> Float {
  return told(recipe, field, page) / ::HUNDRED;
}

auto PHOTO::RECIPE::READ::ticked(
  const PICTURE::Recipe &recipe, STRING::Hot field) -> Flag {
  return told(recipe, field) > 0.5f;
}
