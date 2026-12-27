// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <optional>

#include "../../session.hpp"
#include "../views.bounds.hpp"
#include "../views.rulers.hpp"
#include "move.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace HANDS = TOOLS::HANDLES;

constexpr STRING::Hot NAME = "move.box";
constexpr Whole SHOWN = 965;
constexpr double TURNS = 16;

auto boxed(Whole document) -> std::optional<HANDS::Box> {
  const Flag wanted = MOVE::handed() && MOVE::choice().boxed &&
                      RULERS::GET::extras() && !ROSTER::GET::lent();
  if (!wanted || document == 0 || POSED::GET::standing()) return {};
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  if (picture.selection || picture.piece) return {};
  if (TOOLS::POSE::barred(picture, {}, true).layer != NONE) return {};
  PICTURE::Window all;
  for (const PHOTO::ALIGN::Box &box : PHOTO::ALIGN::boxes(
         picture, PICTURE::TREE::chosen(picture), BOUNDS::drawn))
    all = PHOTO::ALIGN::joined(all, box.window);
  if (PHOTO::ALIGN::empty(all)) return {};
  return HANDS::box(all);
}

auto part(const HANDS::Box &box, Whole region, VIEWPORT::Point at)
  -> HANDS::Part {
  const double unit = HANDLES::unit(region);
  const PICTURE::Spot spot{double(at.x), double(at.y)};
  const HANDS::Part found = HANDS::grip(box, spot, unit);
  if (found < HANDS::INSIDE) return found;
  const Flag turns =
    found == HANDS::OUTSIDE &&
    std::ranges::any_of(box.corners, [&](const PICTURE::Spot &corner) {
      return std::hypot(corner.x - spot.x, corner.y - spot.y) <= ::TURNS * unit;
    });
  return turns ? HANDS::OUTSIDE : HANDS::INSIDE;
}

auto wants(const PRESS::Pull &press) -> Flag {
  const auto box = ::boxed(press.document);
  if (box && ::part(*box, press.region, press.from) != HANDS::INSIDE)
    TRANSFORM::raise(press.document);
  return false;
}

void shown() {
  const Whole front = DOCUMENTS::GET::front();
  const auto box = ::boxed(front);
  if (!box) return;
  HANDLES::show(front, {.box = *box});
  const PRESS::GET::Hover hover = PRESS::GET::hovered();
  if (!hover.over || hover.document != front) return;
  const HANDS::Part under = ::part(*box, hover.region, hover.at);
  if (under != HANDS::INSIDE) HANDLES::wear(hover.region, under, *box);
}

const Flag filed =
  PRESS::offer({.name = ::NAME, .rank = PRESS::FRAME, .wants = ::wants}) &&
  VIEWS::offer(
    Turn{.name = ::NAME, .stage = TURN, .rank = ::SHOWN, .turn = ::shown});

}  // namespace
