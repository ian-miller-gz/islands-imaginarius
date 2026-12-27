// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sample.rules.hpp"

#include <iterator>
#include <utility>

#include "../recipe.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr Whole PAGES = 3;
constexpr Float STRONG = 12.0f;

auto darkening() -> Rule {
  constexpr Float REST[] = {2, 0, 0, 255, 255};
  Vector<Float> values = {3, 0, 0, 140, 84, 255, 214};
  for (Whole page = 0; page < ::PAGES; ++page)
    values.insert(values.end(), std::begin(REST), std::end(REST));
  return RECIPE::made("curves", std::move(values));
}

}  // namespace

auto PHOTO::SAMPLE::curved(Size size, const String &name, Vector<Shade> mask)
  -> Layer {
  auto table = std::make_shared<const Vector<Shade>>(std::move(mask));
  return {
    .facts = {.name = name},
    .tiles = {size, nullptr},
    .form = ADJUSTMENT,
    .mask = selection(Cover{size, 0, std::move(table)}),
    .rule = ::darkening()};
}

auto PHOTO::SAMPLE::vivid(Size size, const String &name) -> Layer {
  return {
    .facts = {.name = name},
    .tiles = {size, nullptr},
    .form = ADJUSTMENT,
    .rule = valued(
      "hue", SHEET::rest(RECIPE::row("hue")->sheet), "saturation", ::STRONG)};
}

auto PHOTO::SAMPLE::valued(
  STRING::Hot name, SHEET::Values values, STRING::Hot field, Float value)
  -> Rule {
  const SHEET::Sheet &sheet = RECIPE::row(name)->sheet;
  values[SHEET::place(sheet, SHEET::find(sheet, field), 0, values)] = value;
  return RECIPE::made(name, std::move(values));
}
