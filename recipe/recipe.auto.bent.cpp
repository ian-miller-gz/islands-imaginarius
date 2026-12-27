// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "recipe.auto.internal.hpp"
#include "recipe.curve.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE;

constexpr STRING::Hot CURVES = "curves", GRAPH = "graph";
constexpr Float FULL = 255, MIDDLE = 0.45f;
constexpr Float DARKEST = 0.7f, LIGHTEST = 1.5f;

auto lit(const Count &count) -> AUTO::Page {
  const AUTO::Ends ends = AUTO::joined(count);
  if (std::ranges::all_of(count.channels, AUTO::flat)) return {ends};
  const Float mean = AUTO::stretched(count.channels[AUTO::LIGHT], ends);
  return {
    ends, AUTO::held(AUTO::middle(mean, ::MIDDLE), ::DARKEST, ::LIGHTEST)};
}

}  // namespace

auto PHOTO::RECIPE::AUTO::button(const Count &count) -> SHEET::Values {
  return levels({::lit(count)});
}

auto PHOTO::RECIPE::AUTO::bent(const Count &count) -> SHEET::Values {
  const auto [ends, middle] = ::lit(count);
  const SHEET::Sheet &sheet = RECIPE::row(::CURVES)->sheet;
  const Float low = Float(ends.low), high = Float(ends.high);
  CURVE::Knots knots = {{low, 0}, {high, ::FULL}};
  if (middle != 1.0f)
    knots = CURVE::added(
      knots,
      {(low + high) / 2, std::round(::FULL * std::pow(0.5f, 1.0f / middle))});
  SHEET::Values values = SHEET::rest(sheet);
  CURVE::put(
    values, SHEET::place(sheet, SHEET::find(sheet, ::GRAPH), 0, values), knots);
  return values;
}
