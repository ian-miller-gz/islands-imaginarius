// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recipe.auto.hpp"

namespace {
using namespace PHOTO;

constexpr STRING::Hot LEVELS = "levels", MENU = "image";

auto point(const PICTURE::Recipe &recipe) -> PICTURE::Point {
  return RECIPE::made(::LEVELS, recipe.values)->point;
}

auto row(
  STRING::Hot name, STRING::Hot title, Whole rank,
  auto (*seed)(const RECIPE::Count &)->SHEET::Values) -> RECIPE::Row {
  return {
    .sheet = {.name = name, .title = title},
    .use = RECIPE::ADJUST,
    .menu = ::MENU,
    .rank = rank,
    .point = ::point,
    .seed = seed};
}

const Flag filed =
  RECIPE::offer(
    ::row("auto.tone", "auto.tone.title", 110, RECIPE::AUTO::tone)) &&
  RECIPE::offer(
    ::row(
      "auto.contrast", "auto.contrast.title", 120, RECIPE::AUTO::contrast)) &&
  RECIPE::offer(
    ::row("auto.colour", "auto.colour.title", 130, RECIPE::AUTO::colour));

}  // namespace
