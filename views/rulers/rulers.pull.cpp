// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <island/window/backend.hpp>
#include <string_view>

#include "rulers.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using RULERS::hand;

constexpr STRING::Hot NAME = "ruler", BUSY = "note.busy";
constexpr Whole PULLED = 104;

Flag pulls = false;
INPUT::Chord keys;

auto pressed(GUI::Handle page) -> STRING::Hot {
  for (const GUI::Event &event : GUI::GET::events(page))
    if (event.kind == GUI::Event::PRESSED)
      for (const STRING::Hot id : {RULERS::NORTH, RULERS::WEST})
        if (event.id == id) return id;
  return "";
}

void begun(Whole region, STRING::Hot ruler) {
  if (STEPS::GET::standing()) return FOOT::note(FOOT::TOLD, ::BUSY);
  ::pulls = true;
  hand() = {
    .region = region,
    .document = REGIONS::GET::document(region),
    .upright = std::string_view(ruler) == RULERS::WEST};
}

void turned() {
  for (Whole region = 0; region < SPLIT::REGIONS; ++region)
    if (PRESS::GET::shown(region))
      if (const STRING::Hot ruler = ::pressed(SPLIT::GET::page(region)); *ruler)
        ::begun(region, ruler);
  if (!::pulls) return;
  const Whole region = hand().region;
  const GUI::Handle page = SPLIT::GET::page(region);
  if (REGIONS::GET::document(region) != hand().document)
    return static_cast<void>(::pulls = false), void(hand() = {});
  const GUI::Position spot = GUI::GET::spot(page);
  const Flag held = GUI::GET::held(page);
  if (held) ::keys = INPUT::GET::chord();
  RULERS::carry(VIEWPORTS::GET::at(region, spot.x, spot.y), ::keys);
  GUI::wear(page, hand().guide.upright ? WINDOW::ACROSS : WINDOW::DOWN);
  if (held) return;
  ::pulls = false;
  RULERS::drop();
}

auto escaped() -> Flag {
  if (!::pulls) return false;
  ::pulls = false;
  hand() = {};
  return true;
}

const Flag filed =
  VIEWS::offer(
    Turn{.name = ::NAME, .stage = TURN, .rank = ::PULLED, .turn = ::turned}) &&
  STEPS::offer(
    STEPS::Step{
      .name = ::NAME,
      .rank = STEPS::PULL,
      .escape = ::escaped,
      .stands = [] { return ::pulls; }});

}  // namespace
