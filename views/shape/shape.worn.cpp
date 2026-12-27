// SPDX-License-Identifier: AGPL-3.0-or-later
#include "shape.hpp"

#include <algorithm>

namespace {
constexpr Whole PARTS = 4;
}  // namespace

using namespace PHOTO;

auto PHOTO::VIEWS::SHAPE::numbers(PICTURE::Colour colour) -> SHEET::Values {
  return {
    Float(colour.red), Float(colour.green), Float(colour.blue),
    Float(colour.alpha)};
}

auto PHOTO::VIEWS::SHAPE::worn(const PICTURE::Recipe &recipe, STRING::Hot field)
  -> SHEET::Values {
  const RECIPE::VECTOR::Figure *one = RECIPE::VECTOR::figure(recipe.name);
  const Whole at = one ? SHEET::find(one->sheet, field) : NONE;
  if (at == NONE) return {};
  if (one->sheet.fields[at].kind == SHEET::COLOUR)
    return numbers(RECIPE::VECTOR::colour(recipe, field));
  return {RECIPE::VECTOR::number(recipe, field)};
}

auto PHOTO::VIEWS::SHAPE::part(const SHEET::Values &values, Whole field)
  -> SHEET::Values {
  const SHEET::Sheet &own = sheet(hand());
  const auto from =
    values.begin() + Integer(SHEET::place(own, field, 0, values));
  const Whole count = own.fields[field].kind == SHEET::COLOUR ? ::PARTS : 1;
  return {from, from + Integer(count)};
}

void PHOTO::VIEWS::SHAPE::lay(
  SHEET::Values &values, Whole field, const SHEET::Values &part) {
  const Whole at = SHEET::place(sheet(hand()), field, 0, values);
  std::ranges::copy(part, values.begin() + Integer(at));
}
