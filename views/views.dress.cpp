// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../disk.hpp"
#include "../session.hpp"
#include "views.dress.internal.hpp"
#include "views.face.sheets.hpp"
#include "views.frame.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PHOTO::DRESS::Shade;
using PHOTO::DRESS::State;

constexpr STRING::Hot NAME = "dress", OWN = "own", LAUNCHER = "launcher";

State held;
Float last = 0.0f;

void wear(const State &state) {
  ::held = state;
  FACE::dress(::held.worn == PHOTO::DRESS::DARK);
}

void looked() {
  ::last = DISK::GET::clock();
  ::wear(PHOTO::DRESS::launched(::held, VIEWS::DRESS::look()));
}

void turned() {
  const Shade now =
    FACE::GET::dark() ? PHOTO::DRESS::DARK : PHOTO::DRESS::LIGHT;
  if (!VIEWS::DRESS::GET::waiting() && now != ::held.worn)
    ::held = PHOTO::DRESS::toggled(::held, now);
  const Float since = DISK::GET::clock() - ::last;
  if (!::held.own && since >= VIEWS::DRESS::PERIOD) ::looked();
}

auto owner(Whole) -> String { return ::held.own ? ::OWN : ::LAUNCHER; }

auto owned(Whole, const String &value) -> Flag {
  if (value != ::OWN) {
    ::held.own ? VIEWS::DRESS::follow()
               : ::wear(PHOTO::DRESS::followed(::held));
    return value == ::LAUNCHER;
  }
  State next = ::held;
  next.own = true;
  ::wear(PHOTO::DRESS::opened(next));
  return true;
}

auto kept(Whole) -> String { return PHOTO::DRESS::named(::held.kept); }

auto keep(Whole, const String &value) -> Flag {
  State next = ::held;
  next.kept = PHOTO::DRESS::shaded(value);
  if (next.kept == PHOTO::DRESS::UNKNOWN) return false;
  ::wear(next.own ? PHOTO::DRESS::opened(next) : next);
  return true;
}

const Flag filed =
  SESSION::VALUES::offer(
    {.key = "theme",
     .first = ::LAUNCHER,
     .whose = SESSION::VALUES::SETTING,
     .get = ::owner,
     .set = ::owned}) &&
  SESSION::VALUES::offer(
    {.key = "shade",
     .first = PHOTO::DRESS::named(PHOTO::DRESS::LIGHT),
     .whose = SESSION::VALUES::SETTING,
     .get = ::kept,
     .set = ::keep}) &&
  VIEWS::offer(Turn{.name = ::NAME, .stage = HEAD, .turn = ::turned});

}  // namespace

void PHOTO::VIEWS::DRESS::open() {
  ::looked();
  ::wear(PHOTO::DRESS::opened(::held));
}

void PHOTO::VIEWS::DRESS::choose(Shade shade) {
  ::wear(PHOTO::DRESS::chosen(::held, shade));
}

void PHOTO::VIEWS::DRESS::follow() {
  ::looked();
  ::wear(PHOTO::DRESS::followed(::held));
}

auto PHOTO::VIEWS::DRESS::GET::state() -> State { return ::held; }

auto PHOTO::VIEWS::DRESS::GET::waiting() -> Flag {
  return FACE::GET::wanted() != FACE::GET::dark();
}
