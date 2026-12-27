// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "strip.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace HANDS = SESSION::COLOURS;

constexpr STRING::Hot AIMED = "hand", REST = "paper.idle";
constexpr PHOTO::PALETTE::Colour BLACK = {.alpha = PHOTO::PALETTE::WHOLE};
constexpr PHOTO::PALETTE::Colour WHITE = {
  PHOTO::PALETTE::WHOLE, PHOTO::PALETTE::WHOLE, PHOTO::PALETTE::WHOLE,
  PHOTO::PALETTE::WHOLE};

struct Square {
  STRING::Hot button = "", ink = "";
  COLOUR::Kind kind = COLOUR::FIRST;
  auto (*colour)() -> PHOTO::PALETTE::Colour = nullptr;
};
const Square SQUARES[] = {
  {"strip.first", "strip.first.ink", COLOUR::FIRST, HANDS::GET::first},
  {"strip.second", "strip.second.ink", COLOUR::SECOND, HANDS::GET::second}};

void aim(COLOUR::Kind kind) {
  COLOUR::aim(kind);
  COLOUR::raise({kind});
}

}  // namespace

void PHOTO::VIEWS::STRIP::colours(GUI::Handle page) {
  const auto clicked = [page](STRING::Hot id) {
    return GUI::GET::clicked(page, id);
  };
  if (clicked("strip.swap")) HANDS::swap();
  if (clicked("strip.default")) HANDS::first(::BLACK), HANDS::second(::WHITE);
  for (const auto &[button, ink, kind, colour] : ::SQUARES) {
    if (clicked(button)) ::aim(kind);
    const Flag aimed = COLOUR::GET::aimed() == kind;
    GUI::set(page, button, GUI::Style{aimed ? ::AIMED : ::REST});
    GUI::set(page, ink, CELLS::coloured(colour()));
  }
}
