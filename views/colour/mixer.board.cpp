// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "mixer.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace HSV = PHOTO::PALETTE::HSV;

constexpr STRING::Hot SQUARE = "mix.square", HUE = "mix.hue";
constexpr STRING::Hot INKS[] = {
  "mix.square", "mix.square.hue", "mix.square.white",
  "mix.square.black"};
constexpr STRING::Hot HUES[] = {"mix.hue", "mix.hue.ink"};
constexpr Float WEST = 8.0f, TOP = 6.0f, STRIP = 16.0f, AIR = 6.0f;
constexpr Float EAST = 62.0f, FOOT = 34.0f;
constexpr Float LEAST = 16.0f;

auto spot(GUI::Handle page, STRING::Hot board) -> COLOUR::Spot {
  if (COLOUR::MIXER::pull().deaf) return {};
  return COLOUR::touched(page, board);
}

void taken(GUI::Handle page) {
  const COLOUR::Kind hand = COLOUR::GET::aimed();
  HSV::Mix mix = COLOUR::GET::mix(hand);
  if (const auto at = ::spot(page, ::SQUARE); at.pulled)
    COLOUR::mix(hand, HSV::square(at.across, at.down, mix));
  if (const auto at = ::spot(page, ::HUE); at.pulled) {
    mix.hue = (1.0f - at.down) * HSV::ROUND;
    COLOUR::mix(hand, mix);
  }
}

void shown(GUI::Handle page) {
  const auto [hue, saturation, value] =
    COLOUR::GET::mix(COLOUR::GET::aimed());
  GUI::set(
    page, "mix.square.hue",
    CELLS::coloured(
      HSV::colour({hue, 1.0f, 1.0f}, PHOTO::PALETTE::WHOLE)));
  COLOUR::mark(page, ::SQUARE, "mix.ring", {saturation, 1.0f - value});
  COLOUR::mark(
    page, ::HUE, "mix.hue.mark", {.down = 1.0f - hue / HSV::ROUND});
}

}  // namespace

auto PHOTO::VIEWS::COLOUR::MIXER::boards() -> Part {
  return {::taken, ::shown};
}

void PHOTO::VIEWS::COLOUR::MIXER::seat(const ROOM::Box &room) {
  const GUI::Handle page = FACE::GET::page(PAGE);
  const Float strip = room.w - ::EAST - ::STRIP;
  const Float wide = std::max(strip - ::AIR - ::WEST, ::LEAST);
  const Float deep = std::max(room.h - ::TOP - ::FOOT, ::LEAST);
  for (const STRING::Hot id : ::INKS)
    GUI::set(page, id, GUI::Extent{wide, deep});
  for (const STRING::Hot id : ::HUES)
    GUI::set(page, id, GUI::Extent{::STRIP, deep});
  GUI::set(page, ::HUE, GUI::Position{strip, ::TOP});
}
