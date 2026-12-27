// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "ramp.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using RAMP::Made;
using RAMP::Ramp;
using RAMP::state;

RAMP::Subject wanted;
Flag asked = false;

auto guessed(const Ramp &ramp) -> RAMP::Whose {
  const String text = RAMP::written(ramp);
  for (const RAMP::Whose one : {RAMP::BOTH, RAMP::FADING})
    if (RAMP::written(RAMP::worn(one, {})) == text) return one;
  return RAMP::OWN;
}

void opened() {
  if (!std::exchange(::asked, false)) return;
  const Made first = {
    RECIPE::STOPS::sorted(::wanted.ramp), ::guessed(::wanted.ramp)};
  state() = {
    .subject = ::wanted, .now = first, .first = first, .settled = first};
  RAMP::choose(RECIPE::STOPS::COLOURS, 0);
}

void turned() {
  const GUI::Handle page = FACE::GET::page(RAMP::NAME);
  RAMP::stops(page);
  RAMP::colours(page);
  RAMP::numbers(page);
  RAMP::readied(page);
  RAMP::show(page);
  RAMP::tell();
}

auto leaving(RAISED::Leaving how) -> Flag {
  RAMP::Standing &now = state();
  if (how == RAISED::ESCAPE &&
      RAMP::written(now.now.ramp) != RAMP::written(now.first.ramp)) {
    now.now = now.first;
    now.subject.take(now.now.ramp, true);
  } else if (now.owed) {
    now.subject.take(now.now.ramp, true);
  }
  return true;
}

const Flag filed = RAISED::offer(
  {.name = RAMP::NAME,
   .panel = "ramp.window",
   .title = "ramp.title",
   .first = "ramp.place",
   .hear = RAMP::heard,
   .opened = ::opened,
   .turn = ::turned,
   .under = RAMP::under,
   .leaving = ::leaving});

}  // namespace

auto PHOTO::VIEWS::RAMP::state() -> Standing & {
  static Standing now;
  return now;
}

void PHOTO::VIEWS::RAMP::raise(const Subject &subject) {
  ::wanted = subject;
  ::asked = true;
  RAISED::raise(NAME, subject.at);
  ::asked = false;
}

auto PHOTO::VIEWS::RAMP::GET::standing() -> Flag {
  return RAISED::GET::stands(NAME);
}

auto PHOTO::VIEWS::RAMP::GET::pulling() -> Flag {
  return standing() && state().owed;
}

auto PHOTO::VIEWS::RAMP::GET::whose(const Ramp &ramp) -> std::optional<Whose> {
  if (written(ramp) != written(state().now.ramp)) return {};
  return state().now.whose;
}
