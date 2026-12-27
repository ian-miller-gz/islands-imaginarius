// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "recipe.halo.hpp"
#include "recipe.style.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE;
using PICTURE::Recipe;
using STYLE::Asked;

constexpr STRING::Hot STROKE = "style.stroke", OVERLAY = "style.overlay";
constexpr Float WIDEST = 250;

enum Position { OUTSIDE, INSIDE, CENTRE };

auto wide(const Recipe &recipe, Whole level, STYLE::Side side) -> Float {
  const Float width = STYLE::length(recipe, "width", level);
  const auto position = Position(told(recipe, "position"));
  if (position == CENTRE) return width / 2.0f;
  return (position == INSIDE) == (side == STYLE::WITHIN) ? width : 0.0f;
}

auto rim(Float width) -> Whole { return Whole(std::ceil(width)) + 1; }

auto reached(const Recipe &recipe, Whole level) -> Whole {
  return ::rim(
    std::max(
      ::wide(recipe, level, STYLE::BENEATH),
      ::wide(recipe, level, STYLE::WITHIN)));
}

auto plain(const PICTURE::Window &window, Float value) -> EDGE::Plane {
  const Whole w = Whole(window.to.x - window.from.x);
  const Whole h = Whole(window.to.y - window.from.y);
  return {w, h, Vector<Float>(w * h, value)};
}

auto stroked(const Asked &asked) -> EDGE::Plane {
  const Float width = ::wide(asked.recipe, asked.level, asked.side);
  if (width <= 0.0f) return ::plain(asked.window, 0.0f);
  EDGE::Shape shape = asked.shape;
  if (asked.side == STYLE::WITHIN) shape.turned = !shape.turned;
  const Whole rim = ::rim(width);
  const PICTURE::Window read = grown(asked.window, rim);
  if (const auto all = EDGE::even(shape, read); all)
    return ::plain(asked.window, *all);
  return EDGE::grown(EDGE::cut(shape, read), width, rim);
}

auto overlaid(const Asked &asked) -> EDGE::Plane {
  return ::plain(asked.window, 1.0f);
}

auto none(const Recipe &, Whole) -> Whole { return 0; }

const Flag filed =
  RECIPE::offer(
    {.sheet = STYLE::sheet(
       ::STROKE, "style.stroke.title", PICTURE::NORMAL, 100, 0,
       {{.id = "width", .least = 1, .most = ::WIDEST, .resting = 3, .bend = 3},
        {.id = "position",
         .kind = SHEET::CHOICE,
         .words = {"outside", "inside", "centre"}}}),
     .use = EFFECT,
     .beneath = true}) &&
  RECIPE::offer(
    {.sheet = STYLE::sheet(
       ::OVERLAY, "style.overlay.title", PICTURE::NORMAL, 100, 0x808080, {}),
     .use = EFFECT}) &&
  STYLE::offer({::STROKE, 50, true, true, ::reached, ::stroked}) &&
  STYLE::offer({::OVERLAY, 30, false, true, ::none, ::overlaid});

}  // namespace
