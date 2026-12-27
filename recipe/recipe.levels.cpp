// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "recipe.auto.hpp"
#include "recipe.table.hpp"

namespace {
using namespace PHOTO;

constexpr Float FULL = 255.0f, LEAST = 2.0f;

struct Levels {
  Float black = 0, run = 1, bend = 1, low = 0, rise = 1;
};

auto levels(const PICTURE::Recipe &recipe, Whole page) -> Levels {
  const auto told = [&](STRING::Hot field) {
    return RECIPE::told(recipe, field, page);
  };
  const Float black = told("black"), low = told("low") / ::FULL;
  const Float white = std::max(told("white"), black + ::LEAST);
  return {
    black / ::FULL, (white - black) / ::FULL, 1.0f / told("middle"), low,
    told("high") / ::FULL - low};
}

auto laid(const Levels &levels, Float value) -> Float {
  const Float part =
    std::clamp((value - levels.black) / levels.run, 0.0f, 1.0f);
  return levels.low + std::pow(part, levels.bend) * levels.rise;
}

auto point(const PICTURE::Recipe &recipe) -> PICTURE::Point {
  const Levels all = ::levels(recipe, 0);
  RECIPE::TABLE::Tables tables;
  for (Whole one = 0; one < tables.size(); ++one)
    tables[one] = RECIPE::TABLE::table(
      [&all, own = ::levels(recipe, one + 1)](Float value) {
        return ::laid(all, ::laid(own, value));
      });
  return RECIPE::TABLE::point(tables);
}

const SHEET::Sheet FORM = {
  .name = "levels",
  .title = "levels.title",
  .fields = {
    {.id = "channel",
     .kind = SHEET::PAGES,
     .words = {"rgb", "red", "green", "blue"}},
    {.id = "histogram", .kind = SHEET::BOARD, .deep = 112},
    {.id = "black", .most = 253, .paged = true},
    {.id = "middle",
     .least = 0.1f,
     .most = 9.99f,
     .resting = 1,
     .places = 2,
     .bend = 3,
     .paged = true},
    {.id = "white", .least = 2, .most = 255, .resting = 255, .paged = true},
    {.id = "low", .most = 255, .paged = true},
    {.id = "high", .most = 255, .resting = 255, .paged = true},
    {.id = "auto", .kind = SHEET::ACT}}};

const Flag filed = RECIPE::offer(
  {.sheet = ::FORM,
   .use = RECIPE::ADJUST,
   .layered = true,
   .menu = "image.adjust",
   .rank = 20,
   .point = ::point,
   .seed = RECIPE::AUTO::button});

}  // namespace
