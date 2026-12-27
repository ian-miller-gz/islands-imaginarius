// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>
#include <utility>

#include "../../session.hpp"
#include "layers.fills.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PHOTO::PALETTE::Colour;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "layers.fills", TITLE = "fill.solid.title";
constexpr Whole AFTER = 25;

struct Mixed {
  Whole document = 0, layer = 0;
  Colour colour;
  Flag owed = true, raised = false;
  String seat;
};
Mixed mixed;

void taken(Colour colour) {
  ::mixed.colour = colour;
  ::mixed.owed = true;
}

auto ours() -> Flag {
  return std::string_view(TRIAL::GET::whose()) == ::NAME;
}

auto mixes() -> Flag {
  return COLOUR::GET::standing() && COLOUR::GET::subject().take == ::taken;
}

auto drawn() -> PICTURE::Picture {
  return LAYERS::FILLS::coloured(
    TRIAL::GET::before(), ::mixed.layer, ::mixed.colour);
}

void raised() {
  ::mixed.seat = LAYERS::FILLS::seat();
  ::mixed.raised = true;
  COLOUR::raise(
    {.kind = COLOUR::GIVEN,
     .at = {LAYERS::PAGE, ::mixed.seat.c_str()},
     .colour = ::mixed.colour,
     .take = ::taken});
}

void ended() {
  const Mixed last = std::exchange(::mixed, {});
  if (!COLOUR::GET::kept()) return void(TRIAL::drop());
  TRIAL::land(PICTURE::STACKED, ::TITLE);
  if (last.layer == 0) DOCK::show("properties");
}

auto dropped() -> Flag {
  const Flag stood = ::mixed.document != 0;
  ::mixed = {};
  if (stood && ::mixes()) RAISED::lower(COLOUR::NAME);
  if (stood && ::ours()) static_cast<void>(TRIAL::drop());
  return stood;
}

auto opened() -> Flag {
  if (::ours()) return true;
  if (::mixed.raised) return ::dropped(), false;
  const TRIAL::Answer answer = TRIAL::open(::mixed.document, ::NAME, false);
  if (answer == TRIAL::REFUSED) ::mixed = {};
  return answer == TRIAL::OPEN;
}

void turned() {
  if (::mixed.document == 0) return;
  const Flag stood = ::ours();
  if (!::opened()) return;
  if (stood && !::mixed.raised) ::raised();
  if (std::exchange(::mixed.owed, false)) TRIAL::show(::drawn());
  if (::mixed.raised && !::mixes()) ::ended();
}

const Flag filed =
  VIEWS::offer(Turn{::NAME, TURN, ::AFTER, ::turned}) &&
  STEPS::offer(
    {.name = ::NAME, .rank = STEPS::PULL, .escape = ::dropped, .stands = [] {
       return ::mixed.document != 0;
     }});

}  // namespace

void PHOTO::VIEWS::LAYERS::FILLS::begin(
  Whole document, Whole layer, Colour colour) {
  ::mixed = {.document = document, .layer = layer, .colour = colour};
}
