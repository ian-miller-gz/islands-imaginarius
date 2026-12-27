// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "ramp.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using RAMP::Spot;
using RAMP::state;
using PHOTO::PALETTE::Colour;
namespace HSV = PHOTO::PALETTE::HSV;
namespace HANDS = SESSION::COLOURS::GET;

constexpr STRING::Hot SQUARE = "ramp.square", HUE = "ramp.hue";
constexpr STRING::Hot HEX = "ramp.hex";

auto part(Float along, Float whole) -> Float {
  return std::clamp(along / whole, 0.0f, 1.0f);
}

void mixed(GUI::Handle page) {
  const Spot at = RAMP::spot(page, ::SQUARE), turn = RAMP::spot(page, ::HUE);
  const auto [w, h] = GUI::GET::extent(page, ::SQUARE);
  HSV::Mix mix = state().mix;
  if (at.stands)
    mix = HSV::square(::part(at.x, w), ::part(at.y, h), mix);
  if (turn.stands) mix.hue = (1.0f - ::part(turn.y, h)) * HSV::ROUND;
  if (mix != state().mix) RAMP::colour(mix);
}

auto typed(GUI::Handle page) -> Flag {
  static Flag stood = false;
  const Flag open =
    GUI::GET::seated(page) && GUI::GET::editing(page) == ::HEX;
  const Flag left = std::exchange(stood, open) && !open;
  return left || GUI::GET::committed(page, ::HEX);
}

void picked(GUI::Handle page) {
  if (GUI::GET::clicked(page, "ramp.first")) RAMP::colour(HANDS::first());
  if (GUI::GET::clicked(page, "ramp.second")) RAMP::colour(HANDS::second());
  Colour colour = RAMP::coloured();
  if (
    ::typed(page) &&
    PHOTO::PALETTE::HEX::colour(String(GUI::GET::text(page, ::HEX)), colour) &&
    colour != RAMP::coloured())
    RAMP::colour(colour);
}

void marked(
  GUI::Handle page, STRING::Hot board, STRING::Hot id, Float across,
  Float down) {
  const auto [wide, high] = GUI::GET::extent(page, board);
  const auto [w, h] = GUI::GET::extent(page, id);
  GUI::set(
    page, id,
    GUI::Position{
      std::clamp(across * wide - w / 2.0f, 0.0f, wide - w),
      std::clamp(down * high - h / 2.0f, 0.0f, high - h)});
}

void shown(GUI::Handle page) {
  const auto &[hue, saturation, value] = state().mix;
  const auto pure = HSV::colour({hue, 1.0f, 1.0f}, PHOTO::PALETTE::WHOLE);
  GUI::set(page, "ramp.square.hue", CELLS::coloured(pure));
  ::marked(page, ::SQUARE, "ramp.ring", saturation, 1.0f - value);
  ::marked(page, ::HUE, "ramp.hue.mark", 0.5f, 1.0f - hue / HSV::ROUND);
  GUI::set(page, "ramp.first.ink", CELLS::coloured(HANDS::first()));
  GUI::set(page, "ramp.second.ink", CELLS::coloured(HANDS::second()));
  if (GUI::GET::seated(page) && GUI::GET::editing(page) == ::HEX) return;
  const String text = PHOTO::PALETTE::HEX::written(RAMP::coloured(), false);
  GUI::set(page, ::HEX, GUI::Text{"#" + text});
}

}  // namespace

void PHOTO::VIEWS::RAMP::colours(GUI::Handle page) {
  if (state().kind != RECIPE::STOPS::COLOURS) return;
  ::mixed(page);
  ::picked(page);
  ::shown(page);
}
