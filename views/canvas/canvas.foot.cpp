// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../composite.hpp"
#include "../../text.hpp"
#include "../../views.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot NAME = "canvas.foot", PLACE = "canvas.place";
constexpr Whole READ = 970;

auto lain(const PRESS::GET::Hover &hover) -> VIEWPORT::Point {
  const auto [x, y] = TOOLS::CROP::beneath(
    VIEWS::CROP::GET::lie(hover.document),
    {double(hover.at.x), double(hover.at.y)});
  return {Float(x), Float(y)};
}

void placed() {
  const PRESS::GET::Hover hover = PRESS::GET::hovered();
  if (!hover.over) return;
  const PICTURE::Picture &picture = SURFACE::GET::shown(hover.document);
  const VIEWPORT::Cell cell = VIEWPORT::cell(::lain(hover));
  if (!VIEWPORT::inside(cell, picture.size)) return;
  FOOT::say(
    FOOT::PLACE, PHOTO::TEXT::fill(
                   ::PLACE, {std::to_string(cell.x), std::to_string(cell.y)}));
  FOOT::say(FOOT::COLOUR, FOOT::written(COMPOSITE::colour(picture, cell)));
}

const Flag filed = VIEWS::offer(
  Turn{.name = ::NAME, .stage = TURN, .rank = ::READ, .turn = ::placed});

}  // namespace
