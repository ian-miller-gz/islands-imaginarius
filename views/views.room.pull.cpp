// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "views.face.hpp"
#include "views.frame.hpp"
#include "views.room.hpp"
#include "views.steps.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using GUI::Event;

constexpr STRING::Hot BASE = "photo", SIDE = "column.side";

struct Pull {
  Flag stands = false;
  Float at = 0.0f;
  Float column = 0.0f;
};
Pull pull;

auto pressed(GUI::Handle page) -> Flag {
  return std::ranges::any_of(GUI::GET::events(page), [](const Event &event) {
    return event.kind == Event::PRESSED && event.id == ::SIDE;
  });
}

auto west() -> Float { return ROOM::GET::plan().column.x - ROOM::AIR; }

void pulled() {
  const GUI::Handle page = FACE::GET::page(::BASE);
  if (::pressed(page)) ::pull = {true, ::west(), ROOM::GET::kept().column};
  if (!::pull.stands) return;
  ::pull.at = GUI::GET::position(page, ::SIDE).x;
  ::pull.stands = GUI::GET::held(page);
}

void followed() {
  if (!::pull.stands || ::pull.at == ::west()) return;
  const Float east = ROOM::GET::window().w - ROOM::AIR;
  ROOM::widen(std::round(east - ::pull.at - ROOM::AIR));
  ROOM::widen(ROOM::GET::plan().column.w);
}

auto dropped() -> Flag {
  if (!::pull.stands) return false;
  ::pull.stands = false;
  return ROOM::widen(::pull.column), true;
}

auto stands() -> Flag { return ::pull.stands; }

const Flag filed =
  VIEWS::offer(Turn{.name = ::SIDE, .stage = HEAD, .turn = ::followed}) &&
  VIEWS::offer(Turn{.name = ::SIDE, .stage = TURN, .turn = ::pulled}) &&
  STEPS::offer(
    {.name = ::SIDE,
     .rank = STEPS::PULL,
     .escape = ::dropped,
     .stands = ::stands});

}  // namespace
