// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>
#include <utility>

#include "brush.sizing.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SIZING::Pulled;
using VIEWPORT::Point;

constexpr STRING::Hot NAME = "brush.sizing";

struct Pull {
  Flag stands = false, ended = false;
  Flag dropped = false;
  Whole document = 0;
  STRING::Hot tool = "";
  Point from;
  Pulled before;
  Flag hard = false;
  SIZING::Rest rest;
};
Pull pull;

void given(const Pulled &now) {
  OWN::set(::pull.tool, "size", now.size);
  OWN::set(::pull.tool, "hardness", now.hardness);
}

void begun(Point at) {
  const PRESS::GET::Hover hover = PRESS::GET::hovered();
  const TOOLS::STROKE::Tip tip = STROKE::GET::tip();
  if (
    tip.size == 0 || !hover.over || PRESS::GET::rank() != NONE ||
    OUTLINE::TIP::GET::veiled(hover.document))
    return;
  ::pull = {
    .stands = true,
    .document = hover.document,
    .tool = ROSTER::GET::options().name,
    .from = at,
    .before = {tip.size, tip.hardness},
    .hard = tip.hard,
    .rest = {false, hover.region, hover.at}};
}

auto kept() -> Flag {
  return !::pull.dropped &&
         REGIONS::GET::document(::pull.rest.region) == ::pull.document &&
         std::string_view(ROSTER::GET::options().name) == ::pull.tool;
}

void followed(Point at) {
  if (!::kept()) return void(::pull.rest.stands = false);
  const Float down = ::pull.hard ? 0.0f : at.y - ::pull.from.y;
  const Pulled now = SIZING::pulled(
    ::pull.before, {at.x - ::pull.from.x, down},
    VIEWPORTS::GET::standing(::pull.rest.region).scale);
  if (now == ::pull.before && !::pull.rest.stands) return;
  ::pull.rest.stands = true;
  ::given(now);
}

void turned() {
  static Flag held = false;
  const auto [down, at] = SIZING::hand();
  const Flag rose = !std::exchange(held, down) && down;
  if (::pull.ended) ::pull = {};
  if (rose) ::begun(at);
  if (!::pull.stands) return;
  if (down) return ::followed(at);
  ::pull.ended = true;
  ::pull.rest.stands = false;
}

auto dropped() -> Flag {
  if (!std::exchange(::pull.rest.stands, false)) return false;
  ::given(::pull.before);
  return ::pull.dropped = true;
}

const Flag filed =
  VIEWS::offer(Turn{.name = ::NAME, .stage = TURN, .turn = ::turned}) &&
  STEPS::offer(
    STEPS::Step{
      .name = ::NAME,
      .rank = STEPS::PULL,
      .escape = ::dropped,
      .stands = [] { return ::pull.rest.stands; }});

}  // namespace

auto PHOTO::VIEWS::SIZING::GET::standing() -> Flag { return ::pull.stands; }

auto PHOTO::VIEWS::SIZING::GET::rest() -> const Rest & { return ::pull.rest; }
