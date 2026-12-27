// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recipe.inks.hpp"
#include "recipe.read.hpp"

namespace {
using namespace PHOTO;
using RECIPE::INKS::Ink, RECIPE::INKS::Inks;

auto ink(const PICTURE::Recipe &recipe, Whole range) -> Ink {
  const auto part = [&](STRING::Hot field) {
    return RECIPE::READ::part(recipe, field, range);
  };
  return {
    range, {part("cyan"), part("magenta"), part("yellow")}, part("black")};
}

auto resting(const Ink &ink) -> Flag {
  return ink.less.red == 0 && ink.less.green == 0 && ink.less.blue == 0 &&
         ink.black == 0;
}

auto point(const PICTURE::Recipe &recipe) -> PICTURE::Point {
  Inks inks{{}, RECIPE::told(recipe, "method") < 0.5f};
  for (Whole range = 0; range < RECIPE::INKS::RANGES; ++range)
    if (const Ink one = ::ink(recipe, range); !::resting(one))
      inks.inks.push_back(one);
  return [inks = std::move(inks)](PICTURE::Strip &strip) {
    if (!inks.inks.empty()) RECIPE::INKS::laid(inks, strip);
  };
}

auto slider(STRING::Hot id) -> SHEET::Field {
  return {.id = id, .least = -100, .most = 100, .paged = true};
}

const SHEET::Sheet SHEET = {
  .name = "selective",
  .title = "selective.title",
  .fields = {
    {.id = "colours",
     .kind = SHEET::PAGES,
     .words =
       {"reds", "yellows", "greens", "cyans", "blues", "magentas", "whites",
        "neutrals", "blacks"}},
    ::slider("cyan"),
    ::slider("magenta"),
    ::slider("yellow"),
    ::slider("black"),
    {.id = "method",
     .kind = SHEET::CHOICE,
     .words = {"relative", "absolute"}}}};

const Flag filed = RECIPE::offer(
  {.sheet = ::SHEET,
   .use = RECIPE::ADJUST,
   .layered = true,
   .menu = "image.adjust",
   .rank = 250,
   .point = ::point});

}  // namespace
