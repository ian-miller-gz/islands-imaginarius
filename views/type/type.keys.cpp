// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.face.sheets.hpp"
#include "../views.hearing.struck.hpp"
#include "type.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using INPUT::KEYS::ESCAPE;
using INPUT::KEYS::Event;
using TYPING::act;

constexpr auto TEXT = INPUT::KEYS::TEXT;

auto listens() -> Flag {
  return TYPING::stands() && *RAISED::GET::standing() == '\0' &&
         *MENU::GET::standing() == '\0' && *QUESTION::GET::standing() == '\0' &&
         FACE::GET::open() == GUI::NONE && !HEARING::GET::given();
}

void drained() {
  if (!::listens()) return;
  for (const Event &event : INPUT::TEXT::drain()) {
    if (TYPING::stands() && TYPING::hear(event)) continue;
    const PHOTO::KEYS::Chord chord{
      event.action, event.codepoint, event.control, event.shift, event.alt};
    if (event.codepoint != ESCAPE)
      HEARING::met({PHOTO::KEYS::folded(chord), true});
  }
}

auto heard(const PHOTO::KEYS::Chord &struck, Flag) -> HEARING::Answer {
  if (!::listens()) return HEARING::PASSED;
  Event event{
    struck.action, struck.code, struck.control, struck.shift, struck.alt};
  if (event.action == ::TEXT && !event.control && !event.shift)
    event.codepoint = Whole(std::tolower(int(event.codepoint)));
  event.chord = INPUT::GET::chord();
  return TYPING::hear(event) ? HEARING::TAKEN : HEARING::PASSED;
}

auto offered() -> Flag {
  HEARING::write(::listens);
  return true;
}

const Flag filed =
  VIEWS::offer(Turn{.name = "type.keys", .stage = HEAD, .turn = ::drained}) &&
  HEARING::offer(
    HEARING::Gate{
      .name = TYPING::NAME, .rank = HEARING::CELL, .hear = ::heard}) &&
  ::offered();

}  // namespace

auto PHOTO::VIEWS::TYPING::hear(const Event &event) -> Flag {
  if (!stands()) return false;
  const Line before = act().edit.now;
  const Flag escape = event.action == ::TEXT && event.codepoint == ESCAPE;
  const Flag closes = event.chord.control || event.pad;
  const Flag ends = escape || (event.action == INPUT::KEYS::ENTER && closes);
  const Flag taken =
    !ends && (clipped(event) || typed(act().edit, event, act().laid));
  if (!taken) return end(true), ends;
  stir();
  if (act().edit.now.words != before.words) refresh();
  return true;
}
