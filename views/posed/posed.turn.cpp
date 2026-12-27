// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../session.hpp"
#include "../../work.hpp"
#include "posed.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using POSED::state;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole SHOWN = 130;
constexpr Whole PATIENCE = 30;

void turned() {
  if (state().document == 0) return;
  POSED::lay();
  POSED::outline();
  POSED::finish(false);
}

void told(const DOCUMENTS::Told &told) {
  POSED::Standing &now = state();
  if (told.document != now.document) return;
  if (now.landed && now.late == 0 && told.way == DOCUMENTS::DONE) return;
  static_cast<void>(POSED::drop());
}

void closed(Whole document) {
  if (document == state().document) static_cast<void>(POSED::drop());
}

auto escaped() -> Flag {
  return PRESS::GET::rank() == NONE && !state().landed && !state().kept &&
         POSED::drop();
}

auto followed() -> Flag {
  Flag whole = true;
  for (Whole region = 0; region < SPLIT::REGIONS; ++region)
    if (const SURFACE::Sight sight = SURFACE::GET::sight(region);
        sight.document == state().document)
      whole =
        SURFACE::followed(sight.document, sight.level) != nullptr && whole;
  return whole;
}

const Flag filed =
  VIEWS::offer(
    Turn{
      .name = POSED::NAME, .stage = TURN, .rank = ::SHOWN, .turn = ::turned}) &&
  VIEWS::offer(
    Turn{
      .name = POSED::NAME,
      .stage = AFTER,
      .turn = [] { POSED::yield(false); }}) &&
  DOCUMENTS::offer({.name = POSED::NAME, .told = ::told, .closed = ::closed}) &&
  STEPS::offer(
    STEPS::Step{
      .name = POSED::NAME,
      .rank = STEPS::PULL,
      .escape = ::escaped,
      .stands = [] { return state().document != 0 && !state().landed; },
      .undoable = [] { return !state().kept; },
      .ends = true});

}  // namespace

void PHOTO::VIEWS::POSED::yield(Flag now) {
  if (!state().landed) return;
  if (now || ::followed() || ++state().late > ::PATIENCE)
    static_cast<void>(drop());
}

void PHOTO::VIEWS::POSED::keep() { state().kept = state().document != 0; }

void PHOTO::VIEWS::POSED::land(const String &act, Flag loose) {
  Standing &now = state();
  if (now.document == 0 || now.landing) return;
  now.landing = true;
  now.kept = false;
  now.loose = loose;
  now.act = act;
}

auto PHOTO::VIEWS::POSED::settle(const String &act, Flag loose) -> Flag {
  land(act, loose);
  finish(true);
  yield(true);
  return !GET::standing();
}
