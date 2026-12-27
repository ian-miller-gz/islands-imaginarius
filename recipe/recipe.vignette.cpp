// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "recipe.vignette.hpp"

namespace {
using namespace PHOTO;
using RECIPE::Field;

auto kernel(const PICTURE::Recipe &recipe, const RECIPE::Place &place)
  -> RECIPE::Kernel {
  const auto part = [&](STRING::Hot field) {
    return RECIPE::told(recipe, field) / 100.0f;
  };
  const RECIPE::VIGNETTE::Oval oval = RECIPE::VIGNETTE::oval(
    place.bounds, part("midpoint"), part("roundness"), part("feather"));
  const Float amount = part("amount");
  return [=](const Field &from, Field &to) {
    RECIPE::VIGNETTE::lay(from, oval, amount, to);
  };
}

const Flag filed = RECIPE::offer(
  {.sheet =
     {.name = "vignette",
      .title = "vignette.title",
      .fields =
        {{.id = "amount", .least = -100, .most = 100, .resting = -40},
         {.id = "midpoint", .least = 0, .most = 100, .resting = 50},
         {.id = "roundness", .least = -100, .most = 100, .resting = 0},
         {.id = "feather", .least = 0, .most = 100, .resting = 50}}},
   .use = RECIPE::SPREAD,
   .menu = "filter.render",
   .rank = 30,
   .kernel = ::kernel});

}  // namespace
