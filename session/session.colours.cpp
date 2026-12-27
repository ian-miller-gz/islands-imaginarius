// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "session.colours.hpp"

namespace {
using PHOTO::PALETTE::Colour;
using PHOTO::PALETTE::WHOLE;

struct Hand {
  Colour first = {0, 0, 0, WHOLE};
  Colour second = {WHOLE, WHOLE, WHOLE, WHOLE};
};
Hand hand;

}  // namespace

void PHOTO::SESSION::COLOURS::first(PALETTE::Colour colour) {
  ::hand.first = colour;
}

void PHOTO::SESSION::COLOURS::second(PALETTE::Colour colour) {
  ::hand.second = colour;
}

void PHOTO::SESSION::COLOURS::swap() {
  std::swap(::hand.first, ::hand.second);
}

auto PHOTO::SESSION::COLOURS::GET::first() -> PALETTE::Colour {
  return ::hand.first;
}

auto PHOTO::SESSION::COLOURS::GET::second() -> PALETTE::Colour {
  return ::hand.second;
}
