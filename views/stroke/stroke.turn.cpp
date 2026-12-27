// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "stroke.ends.hpp"
#include "stroke.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using STROKE::Act;
using STROKE::act;
using STROKE::NAME;

constexpr Whole WALKED = 105;
constexpr Float BUDGET = 0.005f;

void begun(Act &now) {
  now.opened = true;
  now.engine = now.way.begin(
    {.document = now.document,
     .picture = TRIAL::GET::before(),
     .at = now.at,
     .shift = now.shift,
     .alt = now.alt});
  if (!now.engine.turn && !now.engine.timed) return void(STROKE::drop());
  if (now.shift && STROKE::ends().contains(now.document)) {
    const auto [x, y] = STROKE::ends().at(now.document);
    now.engine.reach({x, y});
  }
}

auto opened(Act &now) -> Flag {
  if (now.opened) return true;
  const TRIAL::Answer answer = TRIAL::open(now.document, NAME);
  if (answer == TRIAL::OPEN) ::begun(now);
  if (answer == TRIAL::REFUSED) now = {};
  return now.opened;
}

void turned() {
  Act &now = act();
  if (now.document == 0 || !::opened(now)) return;
  if (std::string_view(TRIAL::GET::whose()) != NAME) {
    now = {};
    return void(PRESS::drop());
  }
  STROKE::walk(now);
  STROKE::laid(now, ::BUDGET);
  if (now.released && now.engine.owed() == 0) STROKE::landed(now);
}

const Flag filed = VIEWS::offer(
  Turn{.name = NAME, .stage = TURN, .rank = ::WALKED, .turn = ::turned});

}  // namespace
