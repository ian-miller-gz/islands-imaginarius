// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include <island/gui/gui.hpp>
#include <island/window/backend.hpp>

#include "../../views.hpp"
#include "../views.picked.hpp"
#include "canvas.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PRESS::Pull;

constexpr STRING::Hot NAME = "hand";
constexpr KEYS::Row KEY = {
  .area = "Tools", .act = "Hand", .chord = {.code = Whole('H')}};
constexpr Whole WORN = 960;

struct Before {
  Whole region = 0, document = 0;
  VIEWPORT::Stand stand;
};
Before before;

auto pulls() -> Flag { return std::string_view(PRESS::GET::taker()) == ::NAME; }

auto wants(const Pull &pull) -> Flag {
  const Flag zooms = ZOOM::GET::spaced() && (pull.control || pull.alt);
  if (!CANVAS::ready() || zooms) return false;
  ::before = {
    pull.region, pull.document, VIEWPORTS::GET::standing(pull.region)};
  return true;
}

void turned(const Pull &pull) {
  if (pull.from.x == pull.to.x && pull.from.y == pull.to.y) return;
  const Float scale = VIEWPORTS::GET::standing(pull.region).scale;
  const auto [x, y] = VIEWPORT::middle(
    VIEWPORTS::GET::window(pull.region).from,
    VIEWPORTS::GET::screen(pull.region), scale);
  VIEWPORTS::stand(
    pull.region,
    {scale, {x + pull.from.x - pull.to.x, y + pull.from.y - pull.to.y}, false});
}

void dropped() {
  if (REGIONS::GET::document(::before.region) == ::before.document)
    VIEWPORTS::stand(::before.region, ::before.stand);
}

void worn() {
  const PRESS::GET::Hover hover = PRESS::GET::hovered();
  if (
    ::pulls() ||
    (hover.over && *PRESS::GET::taker() == '\0' && CANVAS::ready()))
    GUI::wear(SPLIT::GET::page(hover.region), WINDOW::MOVE);
}

const Flag filed =
  ROSTER::offer(
    ROSTER::Tool{
      .name = ::NAME,
      .key = ::KEY,
      .slot = 16,
      .twice = [] { static_cast<void>(ZOOM::fit()); },
      .options = &ZOOM::hand(),
      .got = [] { return SHEET::rest(ZOOM::hand()); },
      .act = ZOOM::press}) &&
  PRESS::offer(
    {.name = ::NAME,
     .rank = PRESS::HAND,
     .wants = ::wants,
     .turn = ::turned,
     .drop = ::dropped}) &&
  VIEWS::offer(
    Turn{.name = ::NAME, .stage = TURN, .rank = ::WORN, .turn = ::worn}) &&
  OUTLINE::TIP::veil([](Whole) { return CANVAS::ready(); });

}  // namespace

auto PHOTO::VIEWS::CANVAS::ready() -> Flag {
  if (FORM::GET::picks() || *PICKED::GET::asked() != '\0')
    return ZOOM::GET::spaced();
  const Flag formed = *FORM::GET::standing() != '\0';
  return ZOOM::GET::spaced() || (formed && !COLOUR::GET::standing()) ||
         (!ROSTER::GET::lent() &&
          std::string_view(ROSTER::GET::hand().name) == ::NAME);
}
