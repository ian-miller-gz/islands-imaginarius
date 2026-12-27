// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "recipe.count.hpp"
#include "recipe.table.hpp"

namespace {
using namespace PHOTO;

constexpr Whole LIGHT = 3, LEVELS = 256;
constexpr Float FULL = 255.0f;

auto seed(const RECIPE::Count &count) -> SHEET::Values {
  const auto &light = count.channels[::LIGHT];
  const auto first =
    std::ranges::find_if(light, [](Whole one) { return one > 0; });
  double all = 0;
  for (const Whole one : light) all += double(one);
  const double least = first == light.end() ? 0.0 : double(*first);
  SHEET::Values values(::LEVELS);
  double sum = 0;
  for (Whole level = 0; level < ::LEVELS; ++level) {
    sum += double(light[level]);
    values[level] =
      all == least
        ? Float(level)
        : ::FULL * Float(std::max((sum - least) / (all - least), 0.0));
  }
  return values;
}

auto point(const PICTURE::Recipe &recipe) -> PICTURE::Point {
  if (recipe.values.size() != ::LEVELS) return [](PICTURE::Strip &) {};
  RECIPE::TABLE::Table table{};
  for (Whole level = 0; level < ::LEVELS; ++level)
    table.at[level] = std::clamp(recipe.values[level] / ::FULL, 0.0f, 1.0f);
  table.at.back() = table.at[::LEVELS - 1];
  return RECIPE::TABLE::point(RECIPE::TABLE::Tables{table, table, table});
}

const Flag filed = RECIPE::offer(
  {.sheet = {.name = "equalize", .title = "equalize.title"},
   .use = RECIPE::ADJUST,
   .menu = "image.adjust",
   .rank = 420,
   .point = ::point,
   .seed = ::seed});

}  // namespace
