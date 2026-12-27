// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "heal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using VIEWPORT::Point;

constexpr STRING::Hot NAME = "source";
constexpr Whole SEATED = 956;
constexpr double ARM = 7;

auto place(const PRESS::GET::Hover &hover) -> Point {
  const SOURCE::Chosen &chosen = SOURCE::GET::chosen();
  const Flag reads = hover.over || STROKE::GET::standing();
  if (!reads || !chosen.by) return chosen.at;
  const PICTURE::Cell by =
    SOURCE::GET::by(hover.document, hover.at, HEAL::aligned());
  return {hover.at.x + Float(by.x), hover.at.y + Float(by.y)};
}

void turned() {
  static Flag stood = false;
  const Whole document = SOURCE::GET::chosen().document;
  if (document == 0 || !HEAL::sourced()) {
    if (std::exchange(stood, false)) WIRE::hide(::NAME);
    return;
  }
  const PRESS::GET::Hover hover = PRESS::GET::hovered();
  const Float scale = VIEWPORTS::GET::standing(hover.region).scale;
  const auto [x, y] = ::place(hover);
  const double arm = ::ARM / double(scale);
  Vector<WIRE::Piece> pieces;
  WIRE::line(
    pieces,
    {{.points = {{x - arm, y}, {x + arm, y}}, .closed = false},
     {.points = {{x, y - arm}, {x, y + arm}}, .closed = false}},
    scale);
  WIRE::show(document, ::NAME, std::move(pieces));
  stood = true;
}

const Flag filed = VIEWS::offer(
  Turn{.name = ::NAME, .stage = TURN, .rank = ::SEATED, .turn = ::turned});

}  // namespace
