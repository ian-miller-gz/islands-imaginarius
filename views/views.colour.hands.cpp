// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.colour.internal.hpp"

namespace {
using namespace PHOTO;
using PHOTO::PALETTE::Colour;
namespace COLOUR = VIEWS::COLOUR;
namespace HANDS = SESSION::COLOURS;
namespace HSV = PHOTO::PALETTE::HSV;

void laid(COLOUR::Kind hand, Colour colour) {
  hand == COLOUR::SECOND ? HANDS::second(colour) : HANDS::first(colour);
}

auto windowed(COLOUR::Kind hand) -> Flag {
  return COLOUR::GET::standing() && COLOUR::GET::subject().kind == hand;
}

}  // namespace

void PHOTO::VIEWS::COLOUR::aim(Kind hand) { state().aimed = hand; }

void PHOTO::VIEWS::COLOUR::mix(Kind hand, const Mix &mix) {
  if (hand > SECOND) return;
  const Colour colour = HSV::colour(mix, GET::held(hand).alpha);
  ::laid(hand, colour);
  state().hands[hand] = {colour, mix, {}};
}

void PHOTO::VIEWS::COLOUR::give(Kind hand, Colour colour) {
  if (hand <= SECOND) ::laid(hand, colour);
}

void PHOTO::VIEWS::COLOUR::follow() {
  for (const Kind hand : {FIRST, SECOND})
    state().hands[hand] = {GET::held(hand), GET::mix(hand), {}};
}

auto PHOTO::VIEWS::COLOUR::GET::held(Kind hand) -> Colour {
  return hand == SECOND ? HANDS::GET::second() : HANDS::GET::first();
}

auto PHOTO::VIEWS::COLOUR::GET::mix(Kind hand) -> Mix {
  if (hand > SECOND) return {};
  if (::windowed(hand)) return now().mix;
  const Mark &last = state().hands[hand];
  const Colour colour = held(hand);
  return colour == last.colour ? last.mix : HSV::mix(colour, last.mix);
}
