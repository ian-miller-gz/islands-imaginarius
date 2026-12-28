// SPDX-License-Identifier: AGPL-3.0-or-later
#include "colour.internal.hpp"
#include "colour.words.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PHOTO::PALETTE::Colour;
namespace HEX = PHOTO::PALETTE::HEX;

constexpr STRING::Hot FIELD = "colour.hex", OLD = "colour.old";

void taken(GUI::Handle page) {
  if (GUI::GET::clicked(page, ::OLD)) {
    const String name = COLOUR::GET::now().name;
    COLOUR::back(COLOUR::GET::first());
    COLOUR::call(name);
  }
  if (!COLOUR::typed(page, ::FIELD)) return;
  Colour colour = COLOUR::GET::trial();
  const String text = String(GUI::GET::text(page, ::FIELD));
  if (COLOUR::WORDS::colour(text, colour) && colour != COLOUR::GET::trial())
    COLOUR::give(colour);
}

auto edited(GUI::Handle page) -> Flag {
  return GUI::GET::seated(page) && GUI::GET::editing(page) == ::FIELD;
}

void shown(GUI::Handle page) {
  const Colour colour = COLOUR::GET::trial();
  const Flag clear = colour.alpha != PHOTO::PALETTE::WHOLE;
  if (!::edited(page))
    GUI::set(page, ::FIELD, GUI::Text{"#" + HEX::written(colour, clear)});
  GUI::set(
    page, "colour.old.ink", CELLS::coloured(COLOUR::GET::first().colour));
  GUI::set(page, "colour.new.ink", CELLS::coloured(colour));
}

}  // namespace

auto PHOTO::VIEWS::COLOUR::hex() -> Part { return {::taken, ::shown}; }
