// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.cells.hpp"

namespace {

constexpr STRING::Hot TICK = "✓", NAME = ".name";
constexpr STRING::Hot ABLE = "paper", IDLE = "paper.idle";
constexpr Float HALF = 0.5f;

}  // namespace

auto PHOTO::VIEWS::CELLS::ticked(
  GUI::Handle page, STRING::Hot id, Flag standing) -> Flag {
  if (!GUI::GET::dialled(page, id)) return standing;
  return GUI::GET::value(page, id) > ::HALF;
}

void PHOTO::VIEWS::CELLS::tick(GUI::Handle page, STRING::Hot id, Flag on) {
  GUI::set(page, id, GUI::Value{on ? 1.0f : 0.0f});
  GUI::set(page, id, GUI::Text{on ? ::TICK : ""});
}

void PHOTO::VIEWS::CELLS::dim(GUI::Handle page, STRING::Hot id, Flag idle) {
  const STRING::Hot style = idle ? ::IDLE : ::ABLE;
  const String name = String(id) + ::NAME;
  GUI::set(page, id, GUI::Style{style});
  GUI::set(page, name.c_str(), GUI::GET::style(page, style).edge);
}

auto PHOTO::VIEWS::CELLS::coloured(PHOTO::PALETTE::Colour colour)
  -> GFX::Color {
  const auto part = [](PHOTO::PALETTE::Channel channel) {
    return Float(channel) / Float(PHOTO::PALETTE::WHOLE);
  };
  return {
    part(colour.red), part(colour.green), part(colour.blue),
    part(colour.alpha)};
}
