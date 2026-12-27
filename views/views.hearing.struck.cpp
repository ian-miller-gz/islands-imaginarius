// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <ranges>

#include "../disk.hpp"
#include "views.face.sheets.hpp"
#include "views.hearing.hpp"
#include "views.hearing.struck.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using HEARING::Struck;
namespace NATIVE = INPUT::KEYS;

constexpr Whole FUNCTIONS = 12, TABLED = NATIVE::FUNCTION + FUNCTIONS;

KEYS::Lone lone;
KEYS::Chord last;
Flag stood = false;
auto (*asked)() -> NATIVE::Event = nullptr;

auto keyed() -> NATIVE::Event {
  NATIVE::Event found;
  for (const FACE::Sheet &sheet : FACE::sheets()) {
    if (sheet.handle == GUI::NONE) continue;
    const NATIVE::Event event = GUI::GET::keyed(sheet.handle);
    if (KEYS::stated(event)) found = event;
  }
  if (KEYS::stated(found) || ::asked == nullptr) return found;
  return ::asked();
}

auto tabled() { return std::views::iota(Whole{1}, ::TABLED + 1); }

auto down() -> Whole {
  for (const Whole code : ::tabled() | std::views::reverse)
    if (INPUT::GET::pressed(code)) return KEYS::folded({.code = code}).code;
  return 0;
}

auto repeated(const KEYS::Chord &chord, Flag held) -> Flag {
  const Flag late = ::stood && KEYS::folded(chord) == ::last;
  const Flag pressed = std::ranges::any_of(::tabled(), INPUT::GET::pressed);
  return KEYS::repeated(chord, {pressed, held || late});
}

auto shifted(const KEYS::Chord &chord) -> Flag {
  if (chord.action != NATIVE::TEXT || chord.control) return false;
  return chord.shift || (chord.code >= 'A' && chord.code <= 'Z');
}

auto late(const KEYS::Heard &heard) -> KEYS::Due {
  const Flag held = ::lone.code != 0 && INPUT::GET::held(::lone.code);
  return KEYS::due(::lone, heard, {DISK::GET::clock(), held});
}

}  // namespace

void PHOTO::VIEWS::HEARING::left(auto (*asked)()->INPUT::KEYS::Event) {
  ::asked = asked;
}

auto PHOTO::VIEWS::HEARING::GET::last() -> const KEYS::Chord & {
  return ::last;
}

auto PHOTO::VIEWS::HEARING::struck(Flag free) -> Struck {
  const KEYS::Heard heard = {::keyed(), ::down(), free, INPUT::GET::chord()};
  const KEYS::Due due = ::late(heard);
  const Flag told = KEYS::stated(heard.event) || heard.down > NATIVE::FUNCTION;
  const std::optional<KEYS::Chord> chord =
    due.chord || !told ? due.chord : KEYS::read(heard);
  const Flag held = std::ranges::any_of(::tabled(), INPUT::GET::held);
  const Flag again = chord && ::repeated(*chord, held);
  ::stood = held;
  if (!chord) return {};
  ::last = KEYS::folded(*chord);
  if (KEYS::summons(::last)) return {.letter = due.repeated ? 0 : ::last.code};
  return {
    .chord = ::last,
    .stands = true,
    .repeated = due.chord ? due.repeated : again,
    .shifted = ::shifted(*chord)};
}
