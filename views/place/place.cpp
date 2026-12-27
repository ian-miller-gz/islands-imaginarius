// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <string>
#include <utility>

#include "../../session.hpp"
#include "../../views.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace PLACE = SESSION::PLACE;

constexpr STRING::Hot NAME = "place", NOTE = "note.placing";
constexpr STRING::Hot BUSY = "note.busy", FULL = "note.limit";
constexpr Float PATIENT = 0.25f;
constexpr Whole SHOWN = 141;

Float since = 0.0f;
Flag noted = false;

auto idle(Whole document) -> Flag {
  return PIECE::GET::idle(document) && !STEPS::GET::standing();
}

void working() {
  const Flag rests = PLACE::GET::working() == 0;
  ::since = rests ? 0.0f : ::since + VIEWS::GET::seconds();
  const Flag late = ::since >= ::PATIENT;
  const Flag held = PLACE::GET::waiting() && STEPS::GET::standing();
  const Float done = std::clamp(PLACE::GET::done(), 0.0f, 1.0f);
  const String percent = std::to_string(Whole(done * 100.0f));
  if (late && held) FOOT::note(FOOT::WORKING, ::BUSY);
  if (late && !held) FOOT::note(FOOT::WORKING, ::NOTE, {percent});
  if (std::exchange(::noted, late) && !late) FOOT::lower(FOOT::WORKING);
}

void landed(const PLACE::Placed &placed) {
  FILES::refused({.answer = placed.answer});
  if (placed.full) FOOT::note(FOOT::TOLD, ::FULL);
  const Flag front = placed.document == SESSION::DOCUMENTS::GET::front();
  if (placed.layers == 1 && front && ::idle(placed.document))
    TRANSFORM::raise(placed.document);
}

void turned() {
  for (const PLACE::Placed &placed : PLACE::GET::landed()) ::landed(placed);
  ::working();
}

const Flag filed =
  VIEWS::offer(
    Turn{.name = ::NAME, .stage = HEAD, .turn = [] { PLACE::turn(::idle); }}) &&
  VIEWS::offer(
    Turn{.name = ::NAME, .stage = TURN, .rank = ::SHOWN, .turn = ::turned});

}  // namespace
