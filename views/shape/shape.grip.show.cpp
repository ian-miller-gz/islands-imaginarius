// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <format>
#include <numbers>

#include "../../session.hpp"
#include "../../text.hpp"
#include "shape.grip.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SHAPE::handle;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace FIGURE = RECIPE::FIGURE;
namespace HANDS = TOOLS::HANDLES;
namespace RESHAPE = SHAPE::RESHAPE;

constexpr STRING::Hot NAME = "shape.grip";
constexpr STRING::Hot LEAN = "canvas.lean", ROUND = "shape.round";
constexpr Whole SHOWN = 966;

auto point(PATH::Point at) -> VIEWPORT::Point {
  return {Float(at.x), Float(at.y)};
}

void knobbed(Whole document, const PICTURE::Recipe &recipe, double unit) {
  Vector<WIRE::Piece> pieces;
  const RESHAPE::Hold hold = handle().grip.hold;
  const auto add = [&](PATH::Point at, RESHAPE::Hold own) {
    WIRE::handle(pieces, ::point(at), hold == own);
  };
  if (recipe.name == FIGURE::LINE) {
    add(RESHAPE::end(recipe, RESHAPE::FIRST), RESHAPE::FIRST);
    add(RESHAPE::end(recipe, RESHAPE::LAST), RESHAPE::LAST);
  }
  if (recipe.name == FIGURE::RECTANGLE) {
    const VIEWPORT::Point at = ::point(RESHAPE::knob(recipe, unit));
    WIRE::handle(pieces, at, true);
    pieces.push_back({at, at, 3.0f, WIRE::LIGHT});
  }
  if (pieces.empty()) return WIRE::hide(::NAME);
  WIRE::show(document, ::NAME, std::move(pieces));
}

void worn(const PICTURE::Recipe &recipe) {
  const PRESS::GET::Hover hover = PRESS::GET::hovered();
  if (!hover.over) return;
  const RESHAPE::Grip under =
    handle().document != 0 ? handle().grip
                           : RESHAPE::grip(
                               recipe, {double(hover.at.x), double(hover.at.y)},
                               HANDLES::unit(hover.region));
  if (under.hold == RESHAPE::NOTHING) return;
  const Flag boxed = under.hold == RESHAPE::BOX;
  HANDLES::wear(
    hover.region, boxed ? under.part : HANDS::INSIDE,
    boxed ? RESHAPE::box(recipe) : HANDS::Box{});
}

void said(const PICTURE::Recipe &recipe) {
  if (handle().document == 0) return;
  const auto told = [&](STRING::Hot id) {
    return double(RECIPE::VECTOR::number(recipe, id));
  };
  const auto whole = [](double one) {
    return std::to_string(std::llround(std::abs(one)));
  };
  if (handle().grip.hold == RESHAPE::ROUND)
    return FOOT::say(
      FOOT::PULL, PHOTO::TEXT::fill(::ROUND, {whole(told("radius"))}));
  const double lean =
    recipe.name == FIGURE::LINE
      ? std::atan2(-told("h"), told("w")) * 180 / std::numbers::pi
      : told("angle");
  FOOT::say(
    FOOT::PULL, PHOTO::TEXT::fill(
                  ::LEAN, {whole(told("w")), whole(told("h")),
                           std::format("{:g}", std::round(lean * 10) / 10)}));
}

void shown() {
  const Whole front = DOCUMENTS::GET::front();
  const PICTURE::Rule rule = SHAPE::gripped(front);
  if (!rule) return WIRE::hide(::NAME);
  if (rule->name != FIGURE::LINE)
    HANDLES::show(front, {.box = RESHAPE::box(*rule)});
  ::knobbed(front, *rule, HANDLES::unit(SPLIT::GET::focus()));
  ::worn(*rule);
  ::said(*rule);
}

const Flag filed = VIEWS::offer(
  Turn{
    .name = "shape.grip.show",
    .stage = TURN,
    .rank = ::SHOWN,
    .turn = ::shown});

}  // namespace
