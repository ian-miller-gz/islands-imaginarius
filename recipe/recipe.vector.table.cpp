// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "recipe.vector.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE;

auto filed() -> Map<String, VECTOR::Figure> & {
  static Map<String, VECTOR::Figure> figures;
  return figures;
}

}  // namespace

auto PHOTO::RECIPE::VECTOR::offer(const Figure &figure) -> Flag {
  return ::filed().try_emplace(figure.sheet.name, figure).second &&
         RECIPE::offer(
           {.sheet = figure.sheet, .use = MAKE, .kernel = VECTOR::kernel});
}

auto PHOTO::RECIPE::VECTOR::figure(const String &name) -> const Figure * {
  const auto at = ::filed().find(name);
  return at == ::filed().end() ? nullptr : &at->second;
}

auto PHOTO::RECIPE::VECTOR::number(
  const PICTURE::Recipe &recipe, STRING::Hot id) -> Float {
  return RECIPE::told(recipe, id);
}

auto PHOTO::RECIPE::VECTOR::colour(
  const PICTURE::Recipe &recipe, STRING::Hot id) -> PICTURE::Colour {
  const Figure *one = figure(recipe.name);
  const Whole field = one ? SHEET::find(one->sheet, id) : PHOTO::NONE;
  if (field == PHOTO::NONE) return {};
  const Whole at = SHEET::place(one->sheet, field, 0, recipe.values);
  if (at + 4 > recipe.values.size()) return {};
  const auto channel = [&](Whole part) {
    const Float value = std::clamp(recipe.values[at + part], 0.0f, 255.0f);
    return PICTURE::Channel(value + 0.5f);
  };
  return {channel(0), channel(1), channel(2), channel(3)};
}

auto PHOTO::RECIPE::VECTOR::with(
  const PICTURE::Rule &rule, STRING::Hot id, const SHEET::Values &values)
  -> PICTURE::Rule {
  const Figure *one = figure(rule->name);
  const Whole field = one ? SHEET::find(one->sheet, id) : PHOTO::NONE;
  if (field == PHOTO::NONE) return rule;
  SHEET::Values changed = rule->values;
  const Whole at = SHEET::place(one->sheet, field, 0, changed);
  for (Whole part = 0; part < values.size(); ++part)
    if (at + part < changed.size()) changed[at + part] = values[part];
  return made(rule->name, std::move(changed), rule->words);
}
