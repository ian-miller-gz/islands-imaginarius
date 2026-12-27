// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recipe.style.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE;
using PICTURE::Recipe;
using STYLE::Asked;

constexpr STRING::Hot SHADOW = "style.shadow", INNER = "style.inner";
constexpr STRING::Hot GLOW = "style.glow";
constexpr Float WIDEST = 250, FARTHEST = 500, PALE = 0xffffbe;

auto softened(
  EDGE::Soft soft, const Recipe &recipe, STRING::Hot part, Whole level)
  -> EDGE::Soft {
  const Float size = STYLE::length(recipe, "size", level);
  const Float share = told(recipe, part) / 100.0f;
  soft.grown = size * share;
  soft.sigma = size * (1.0f - share) / 2.0f;
  return soft;
}

auto shadowed(const Recipe &recipe, Whole level) -> EDGE::Soft {
  return ::softened(STYLE::thrown(recipe, level), recipe, "spread", level);
}
auto inner(const Recipe &recipe, Whole level) -> EDGE::Soft {
  return ::softened(STYLE::thrown(recipe, level), recipe, "choke", level);
}
auto glowing(const Recipe &recipe, Whole level) -> EDGE::Soft {
  return ::softened({}, recipe, "spread", level);
}

template <auto (*SOFT)(const Recipe &recipe, Whole level)->EDGE::Soft>
auto reach(const Recipe &recipe, Whole level) -> Whole {
  return EDGE::reach(SOFT(recipe, level));
}

template <auto (*SOFT)(const Recipe &recipe, Whole level)->EDGE::Soft>
auto cover(const Asked &asked) -> EDGE::Plane {
  EDGE::Shape shape = asked.shape;
  if (asked.side == STYLE::WITHIN) shape.turned = !shape.turned;
  return EDGE::soft(shape, asked.window, SOFT(asked.recipe, asked.level));
}

auto fields(STRING::Hot part, Flag thrown) -> Vector<SHEET::Field> {
  Vector<SHEET::Field> made;
  if (thrown)
    made = {
      {.id = "angle", .least = -180, .most = 180, .resting = 120},
      {.id = "distance", .most = ::FARTHEST, .resting = 3, .bend = 3}};
  made.push_back({.id = part});
  made.push_back({.id = "size", .most = ::WIDEST, .resting = 7, .bend = 3});
  return made;
}

const Flag filed =
  RECIPE::offer(
    {.sheet = STYLE::sheet(
       ::SHADOW, "style.shadow.title", PICTURE::MULTIPLY, 35, 0,
       ::fields("spread", true)),
     .use = EFFECT,
     .beneath = true}) &&
  RECIPE::offer(
    {.sheet = STYLE::sheet(
       ::INNER, "style.inner.title", PICTURE::MULTIPLY, 35, 0,
       ::fields("choke", true)),
     .use = EFFECT}) &&
  RECIPE::offer(
    {.sheet = STYLE::sheet(
       ::GLOW, "style.glow.title", PICTURE::SCREEN, 35, ::PALE,
       ::fields("spread", false)),
     .use = EFFECT,
     .beneath = true}) &&
  STYLE::offer(
    {::SHADOW, 10, true, false, ::reach<::shadowed>, ::cover<::shadowed>}) &&
  STYLE::offer(
    {::GLOW, 20, true, false, ::reach<::glowing>, ::cover<::glowing>}) &&
  STYLE::offer({::INNER, 40, false, true, ::reach<::inner>, ::cover<::inner>});

}  // namespace
