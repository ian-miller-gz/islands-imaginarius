// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recipe.style.hpp"

#include <algorithm>
#include <cmath>
#include <numbers>

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE;
using PICTURE::Rule;
using STYLE::Row;

constexpr Float HALF = 180.0f;

auto filed() -> Vector<Row> & {
  static Vector<Row> rows;
  return rows;
}

auto rank(const Rule &rule) -> Whole {
  const Row *row = STYLE::row(rule->name);
  return row ? row->rank : NONE;
}

}  // namespace

auto PHOTO::RECIPE::STYLE::offer(const Row &row) -> Flag {
  Vector<Row> &rows = ::filed();
  rows.insert(std::ranges::upper_bound(rows, row.rank, {}, &Row::rank), row);
  return true;
}

auto PHOTO::RECIPE::STYLE::rows() -> const Vector<Row> & { return ::filed(); }

auto PHOTO::RECIPE::STYLE::row(const String &name) -> const Row * {
  const auto at = std::ranges::find_if(
    ::filed(), [&name](const Row &row) { return name == row.name; });
  return at == ::filed().end() ? nullptr : &*at;
}

auto PHOTO::RECIPE::STYLE::shown(const PICTURE::Recipe &recipe) -> Flag {
  return row(recipe.name) != nullptr && told(recipe, "shown") > 0.0f &&
         told(recipe, "opacity") > 0.0f;
}

auto PHOTO::RECIPE::STYLE::length(
  const PICTURE::Recipe &recipe, STRING::Hot field, Whole level) -> Float {
  return told(recipe, field) / Float(Whole{1} << level);
}

auto PHOTO::RECIPE::STYLE::thrown(const PICTURE::Recipe &recipe, Whole level)
  -> EDGE::Soft {
  const Float angle =
    told(recipe, "angle") * std::numbers::pi_v<Float> / ::HALF;
  const Float distance = told(recipe, "distance");
  const Float by = 1.0f / Float(Whole{1} << level);
  return {
    .x = -std::round(distance * std::cos(angle)) * by,
    .y = std::round(distance * std::sin(angle)) * by};
}

auto PHOTO::RECIPE::STYLE::put(Vector<Rule> effects, Rule rule)
  -> Vector<Rule> {
  const auto same = std::ranges::find_if(
    effects, [&rule](const Rule &one) { return one->name == rule->name; });
  if (same != effects.end()) {
    *same = std::move(rule);
    return effects;
  }
  const auto over = std::ranges::upper_bound(effects, ::rank(rule), {}, ::rank);
  effects.insert(over, std::move(rule));
  return effects;
}

auto PHOTO::RECIPE::STYLE::found(
  const Vector<Rule> &effects, const String &name) -> Rule {
  for (const Rule &one : effects)
    if (one->name == name) return one;
  return nullptr;
}
