// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <island/window/backend.hpp>

#include "../../session.hpp"
#include "rulers.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using RULERS::hand;

constexpr STRING::Hot NAME = "guide", MOVES = "move";
constexpr Float NEAR = 4.0f;
constexpr Whole WORN = 960;

auto under(Whole region, Whole document, VIEWPORT::Point at) -> Whole {
  if (!RULERS::GET::guides()) return NONE;
  Float least = ::NEAR * Float(HANDLES::unit(region));
  Whole found = NONE, place = 0;
  for (const auto &[upright, line] :
       SESSION::DOCUMENTS::GET::picture(document).guides) {
    const Float far = std::abs((upright ? at.x : at.y) - line);
    if (far <= least) found = place, least = far;
    ++place;
  }
  return found;
}

auto moves() -> Flag {
  return std::string_view(ROSTER::GET::hand().name) == ::MOVES &&
         !ROSTER::GET::lent();
}

auto wants(const PRESS::Pull &pull) -> Flag {
  if (!::moves() && !pull.control) return false;
  const Whole place = ::under(pull.region, pull.document, pull.from);
  if (place == NONE) return false;
  const PICTURE::Guide guide =
    SESSION::DOCUMENTS::GET::picture(pull.document).guides[place];
  hand() = {
    .region = pull.region,
    .document = pull.document,
    .guide = guide,
    .upright = guide.upright,
    .place = place,
    .inside = true};
  return true;
}

void turned(const PRESS::Pull &pull) {
  if (hand().document == 0) return;
  if (pull.dragged) RULERS::carry(pull.to, pull.now);
  if (pull.closed && pull.dragged) RULERS::drop();
  if (pull.closed) hand() = {};
}

void worn() {
  const PRESS::GET::Hover hover = PRESS::GET::hovered();
  const Flag pulls = std::string_view(PRESS::GET::taker()) == ::NAME;
  if (!pulls && (*PRESS::GET::taker() != '\0' || !hover.over || !::moves()))
    return;
  const Whole place =
    pulls ? NONE : ::under(hover.region, hover.document, hover.at);
  if (!pulls && place == NONE) return;
  const Flag upright =
    pulls ? hand().guide.upright
          : SESSION::DOCUMENTS::GET::picture(hover.document).guides[place].upright;
  GUI::wear(
    SPLIT::GET::page(hover.region), upright ? WINDOW::ACROSS : WINDOW::DOWN);
}

const Flag filed =
  PRESS::offer(
    {.name = ::NAME,
     .rank = PRESS::PIECE,
     .wants = ::wants,
     .turn = ::turned,
     .drop = [] { hand() = {}; }}) &&
  VIEWS::offer(
    Turn{.name = ::NAME, .stage = TURN, .rank = ::WORN, .turn = ::worn});

}  // namespace
