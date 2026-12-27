// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recipe.auto.hpp"
#include "recipe.curve.hpp"
#include "recipe.table.hpp"

namespace {
using namespace PHOTO;
using RECIPE::CURVE::Spline;

constexpr Float FULL = 255.0f;

auto line(const PICTURE::Recipe &recipe, Whole page) -> Spline {
  const SHEET::Sheet &sheet = RECIPE::row(recipe.name)->sheet;
  const Whole at =
    SHEET::place(sheet, SHEET::find(sheet, "graph"), page, recipe.values);
  return RECIPE::CURVE::spline(RECIPE::CURVE::knots(recipe.values, at));
}

auto point(const PICTURE::Recipe &recipe) -> PICTURE::Point {
  const Spline all = ::line(recipe, 0);
  RECIPE::TABLE::Tables tables;
  for (Whole one = 0; one < tables.size(); ++one)
    tables[one] =
      RECIPE::TABLE::table([&all, own = ::line(recipe, one + 1)](Float value) {
        const Float first = RECIPE::CURVE::at(own, value * ::FULL);
        return RECIPE::CURVE::at(all, first) / ::FULL;
      });
  return RECIPE::TABLE::point(tables);
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "curves",
      .title = "curves.title",
      .fields =
        {{.id = "channel",
          .kind = SHEET::PAGES,
          .words = {"rgb", "red", "green", "blue"}},
         {.id = "graph", .kind = SHEET::CURVE, .paged = true, .deep = 192},
         {.id = "auto", .kind = SHEET::ACT}}},
   .use = RECIPE::ADJUST,
   .layered = true,
   .menu = "image.adjust",
   .rank = 30,
   .point = ::point,
   .seed = RECIPE::AUTO::bent});

}  // namespace
