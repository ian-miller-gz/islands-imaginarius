// SPDX-License-Identifier: AGPL-3.0-or-later
#include <ranges>
#include <string_view>

#include "../../composite.hpp"
#include "pick.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PRESS::Pull;

PICK::Pulling now;

auto hidden(const PICTURE::Picture &picture) -> Flag {
  if (!PICK::GET::choice().aimed) return false;
  const Flag shown = PICTURE::layer(picture, picture.aimed).facts.shown;
  if (!shown) FOOT::note(FOOT::TOLD, "note.hidden");
  return !shown;
}

auto handed(Flag other) -> COLOUR::Kind {
  const Flag second = COLOUR::GET::aimed() == COLOUR::SECOND;
  return second != other ? COLOUR::SECOND : COLOUR::FIRST;
}

auto held() -> Flag {
  return std::string_view(ROSTER::GET::hand().name) == PICK::NAME;
}

void begun(const Pull &pull) {
  ::now = {
    .stands = true,
    .last = VIEWPORT::cell(pull.from),
    .window = COLOUR::GET::standing(),
    .hand = ::held() ? ::handed(pull.alt) : COLOUR::FIRST,
    .before = COLOUR::GET::now(),
    .old = {}};
  ::now.old = PICK::worn(::now);
}

void turned(const Pull &pull) {
  const PICTURE::Picture &picture = SURFACE::GET::shown(pull.document);
  if (!::now.stands) {
    if (::hidden(picture)) return static_cast<void>(PRESS::drop());
    ::begun(pull);
  }
  const PICTURE::Cell to = VIEWPORT::cell(pull.to);
  if (const auto colour = PICK::found(picture, ::now.last, to))
    PICK::give(::now, *colour);
  ::now.last = to;
  if (pull.closed) ::now.stands = false;
}

void dropped() {
  if (!::now.stands) return;
  ::now.stands = false;
  if (!::now.window) return PICK::give(::now, ::now.old);
  if (COLOUR::GET::standing()) COLOUR::back(::now.before);
}

auto asked(const Pull &pull) -> Flag {
  if (!::held()) return false;
  const PICTURE::Picture &picture = SURFACE::GET::shown(pull.document);
  if (::hidden(picture)) return true;
  const PICTURE::Cell at = VIEWPORT::cell(pull.from);
  if (const auto colour = PICK::found(picture, at, at))
    PICK::give(
      {.window = COLOUR::GET::standing(), .hand = ::handed(true)}, *colour);
  return true;
}

const Flag filed = PRESS::offer(
  {.name = PICK::NAME,
   .rank = PRESS::PICK,
   .wants =
     [](const Pull &pull) {
       return !ROSTER::GET::lent() && PICK::GET::picks(pull.alt);
     },
   .turn = ::turned,
   .drop = ::dropped,
   .asked = ::asked});

}  // namespace

auto PHOTO::VIEWS::PICK::pulling() -> const Pulling & { return ::now; }

auto PHOTO::VIEWS::PICK::GET::ring() -> Ring {
  if (!::now.stands) return {};
  return {.stands = true, .now = worn(::now), .old = ::now.old};
}
