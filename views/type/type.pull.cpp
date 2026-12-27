// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <string_view>

#include "../../disk.hpp"
#include "type.box.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PRESS::Pull;
using TYPING::act;

constexpr double AROUND = 8;
constexpr Float TWICE = 0.4f;

struct Hand {
  Flag selects = false;
  Whole mark = 0;
  Float last = -1.0f;
};
Hand hand;
TYPING::Side box;

auto held() -> Flag {
  return std::string_view(ROSTER::GET::hand().name) == TYPING::NAME;
}

auto wants(const Pull &pull) -> Flag {
  return ::held() && !pull.control && !act().ending;
}

auto placed(VIEWPORT::Point at) -> PATH::Point {
  return {double(at.x), double(at.y)};
}

auto around(Whole region) -> double {
  const double scale = double(VIEWPORTS::GET::standing(region).scale);
  return scale > 0 ? ::AROUND / scale : 0;
}

auto byte(PATH::Point at) -> Whole {
  return FONTS::nearest(
    act().laid, act().edit.now.words,
    TYPING::turned(RECIPE::LETTERS::back(*act().rule), at));
}

void seated(PATH::Point at, Flag shift) {
  const Whole place = ::byte(at);
  const Float now = DISK::GET::clock();
  const Flag twice = place == ::hand.mark && now - ::hand.last < ::TWICE;
  const Whole mark = shift ? act().edit.now.mark : place;
  ::hand = {!twice, mark, now};
  twice ? TYPING::word(act().edit, place)
        : TYPING::seat(act().edit, place, mark);
  TYPING::stir();
}

void begun(const Pull &pull) {
  const PATH::Point at = ::placed(pull.from);
  const double around = ::around(pull.region);
  if (TYPING::stands() && pull.document == act().document) {
    if (const Integer side = TYPING::side(at, around); side != 0)
      return void(::box = {.side = side, .from = at, .start = act().rule});
    if (TYPING::within(at, around)) return ::seated(at, pull.shift);
    return TYPING::end(true);
  }
  if (act().document != 0) return TYPING::end(true);
  const Whole layer = TYPING::under(pull.document, at);
  if (layer == 0) {
    ::box = {.fresh = true, .from = at};
    return TYPING::begin(pull.document, {std::round(at.x), std::round(at.y)});
  }
  if (TYPING::enter(pull.document, layer)) ::seated(at, false);
}

void turned(const Pull &pull) {
  if (pull.opened) ::hand.selects = false, ::box = {}, ::begun(pull);
  if (!TYPING::stands()) return;
  if (::box && pull.dragged)
    TYPING::pulled(::box, ::placed(pull.to), ::around(pull.region));
  if (!::hand.selects) return;
  const Whole at = ::byte(::placed(pull.to));
  if (pull.dragged && at != act().edit.now.at) {
    TYPING::seat(act().edit, at, ::hand.mark);
    TYPING::stir();
  }
  if (pull.closed) ::hand.selects = false;
}

const Flag filed = PRESS::offer(
  {.name = TYPING::NAME,
   .rank = PRESS::TOOL,
   .wants = ::wants,
   .turn = ::turned});

}  // namespace
