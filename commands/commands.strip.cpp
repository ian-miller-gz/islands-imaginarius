// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <string_view>

#include "../session.hpp"
#include "../views.hpp"
#include "commands.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace SLOTS = PHOTO::TOOLS::SLOTS;
namespace HANDS = SESSION::COLOURS::GET;

constexpr STRING::Hot NAME = "tool", TOLD = "tool [<name>]";

auto coloured(PHOTO::PALETTE::Colour colour) -> String {
  return PHOTO::PALETTE::HEX::written(colour, true);
}

auto shown() -> String {
  const Vector<SLOTS::Seat> seats = ROSTER::GET::seats();
  String said;
  for (Whole slot = 0; slot < SLOTS::COUNT; ++slot) {
    const Whole tool = SLOTS::shown(seats, ROSTER::GET::place(), slot);
    if (tool == NONE) continue;
    said += std::format(" {}:{}", slot, ROSTER::GET::tools()[tool].name);
  }
  return said;
}

void told(SHELL::Session &session) {
  const ROSTER::Tool &hand = ROSTER::GET::hand();
  const Flag second = COLOUR::GET::aimed() == COLOUR::SECOND;
  session.print(
    std::format(
      "tool {} slot {} first {} second {} aimed {} menu {} slots{}", hand.name,
      Integer(hand.slot), ::coloured(HANDS::first()),
      ::coloured(HANDS::second()), second ? "second" : "first",
      *MENU::GET::standing() == '\0' ? "none" : MENU::GET::standing(),
      ::shown()));
}

void taken(SHELL::Session &session) {
  const Vector<String> &said = session.arguments;
  if (said.size() == 1) return ::told(session);
  ROSTER::take(said[1].c_str());
  if (said[1] != ROSTER::GET::hand().name)
    return COMMANDS::refused(session, ::TOLD);
}

const Flag filed = COMMANDS::offer({::NAME, "", ::TOLD, ::taken});

}  // namespace
