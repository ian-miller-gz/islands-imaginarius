// SPDX-License-Identifier: AGPL-3.0-or-later
#include "mixer.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using COLOUR::Kind;
namespace MIXER = COLOUR::MIXER;

constexpr Whole READ = 20, SHOWN = 121;
constexpr STRING::Hot AIMED = "hand", REST = "paper.idle";

struct Square {
  STRING::Hot button = "", ink = "";
  Kind hand = COLOUR::FIRST;
};
constexpr Square SQUARES[] = {
  {"mix.first", "mix.first.ink", COLOUR::FIRST},
  {"mix.second", "mix.second.ink", COLOUR::SECOND}};

void turned() {
  const GUI::Handle page = FACE::GET::page(MIXER::PAGE);
  COLOUR::follow();
  MIXER::read(page);
  for (const auto &[button, ink, hand] : ::SQUARES)
    if (GUI::GET::clicked(page, button)) COLOUR::aim(hand);
}

void inked(GUI::Handle page, STRING::Hot id, COLOUR::Colour colour) {
  GUI::set(page, id, CELLS::coloured(colour));
}

void written() {
  COLOUR::follow();
  if (!DOCK::GET::shown("colour")) return;
  const GUI::Handle page = FACE::GET::page(MIXER::PAGE);
  MIXER::boards().write(page);
  MIXER::cells().write(page);
  const Kind aimed = COLOUR::GET::aimed();
  const COLOUR::Colour old = MIXER::old(aimed), now = COLOUR::GET::held(aimed);
  ::inked(page, "mix.old.ink", old);
  ::inked(page, "mix.now.ink", now);
  GUI::set(page, "mix.pair", GUI::Visibility{old != now});
  for (const auto &[button, ink, hand] : ::SQUARES) {
    GUI::set(page, button, GUI::Style{hand == aimed ? ::AIMED : ::REST});
    ::inked(page, ink, COLOUR::GET::held(hand));
  }
}

auto taken(Whole rank, void (*turn)()) -> Turn {
  return {.name = MIXER::PAGE, .stage = TURN, .rank = rank, .turn = turn};
}

const Flag filed = VIEWS::offer(::taken(::READ, ::turned)) &&
                   VIEWS::offer(::taken(::SHOWN, ::written)) &&
                   FACE::offer(
                     FACE::Page{
                       .name = MIXER::PAGE,
                       .layout = MIXER::PAGE,
                       .rank = FACE::PANEL,
                       .panel = "mix.panel",
                       .seat = DOCK::GET::seat}) &&
                   DOCK::offer(
                     DOCK::Panel{
                       .name = "colour",
                       .page = MIXER::PAGE,
                       .title = "dock.colour",
                       .group = DOCK::COLOUR,
                       .turn = MIXER::seat,
                       .key = "Colour"});

}  // namespace
