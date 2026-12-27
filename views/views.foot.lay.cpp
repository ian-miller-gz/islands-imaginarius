// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../work.hpp"
#include "views.face.hpp"
#include "views.foot.internal.hpp"
#include "views.room.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using FOOT::Said;

constexpr STRING::Hot BASE = "photo", NOTE = "foot.note", BAR = "foot.bar";
constexpr STRING::Hot SIZE_OF = "foot.size";
constexpr STRING::Hot COLOUR = "foot.colour";
constexpr STRING::Hot LABELS[] = {"foot.place", ::COLOUR};
constexpr STRING::Hot DOOR = "reading.door", PLAIN = "reading";
constexpr STRING::Hot MUTED = "muted", REFUSED = "refused";
constexpr Float LETTERS = 13.0f, DOWN = 8.0f, AIR = 12.0f;
constexpr Float WEST = 360.0f;

void (*raise)() = nullptr;

auto noted(const Said &said) -> const String & {
  const auto &notes = said.notes;
  for (Whole rank = FOOT::RANKS - 1; rank > FOOT::LINE; --rank)
    if (!notes[rank].empty()) return notes[rank];
  const String &pull = said.readings[FOOT::PULL];
  return pull.empty() ? notes[FOOT::LINE] : pull;
}

auto west(GUI::Handle page, const String &note) -> Float {
  const Float need = ROOM::wide(note, ::LETTERS);
  return ::WEST + need <= ROOM::GET::plan().foot.w
           ? ::WEST
           : GUI::GET::position(page, ::COLOUR).x;
}

void barred(GUI::Handle page, const String &note, Float west) {
  const Float done = WORK::ACTS::GET::done();
  const Flag works = *WORK::ACTS::GET::note() != '\0' && done > 0.0f;
  GUI::set(page, ::BAR, GUI::Visibility{works});
  if (!works) return;
  const Float east = west + ROOM::wide(note, ::LETTERS) + ::AIR;
  GUI::set(page, ::BAR, GUI::Position{east, ::DOWN});
  GUI::set(page, ::BAR, GUI::Fraction{done});
}

void sized(GUI::Handle page, const String &size) {
  const Flag door = ::raise != nullptr;
  GUI::set(page, ::SIZE_OF, GUI::Visibility{!size.empty()});
  GUI::set(page, ::SIZE_OF, GUI::Style{door ? ::DOOR : ::PLAIN});
  GUI::set(page, ::SIZE_OF, GUI::Text{size});
  const Flag pressed = GUI::GET::clicked(page, ::SIZE_OF);
  if (pressed && door && FACE::GET::over() == page) ::raise();
}

}  // namespace

void PHOTO::VIEWS::FOOT::sized(void (*raise)()) { ::raise = raise; }

void PHOTO::VIEWS::FOOT::lay(const Said &said) {
  const GUI::Handle page = FACE::GET::page(::BASE);
  ::sized(page, said.readings[SIZE]);
  for (Whole reading = 0; reading < std::size(::LABELS); ++reading)
    GUI::set(page, ::LABELS[reading], GUI::Text{said.readings[reading]});
  const Float west = ::west(page, ::noted(said));
  const Float room = std::max(ROOM::GET::plan().foot.w - west, 0.0f);
  GUI::set(page, ::NOTE, GUI::Position{west, GUI::GET::position(page, ::NOTE).y});
  GUI::set(page, ::COLOUR, GUI::Visibility{west >= ::WEST});
  const String note = ROOM::cut(::noted(said), ::LETTERS, room);
  const String &told = said.notes[TOLD];
  const Flag refused = !said.notes[ALARM].empty() ||
                       (said.refused && !told.empty() && ::noted(said) == told);
  GUI::set(page, ::NOTE, GUI::Style{refused ? ::REFUSED : ::MUTED});
  GUI::set(page, ::NOTE, GUI::Extent{room, GUI::GET::extent(page, ::NOTE).h});
  GUI::set(page, ::NOTE, GUI::Text{note});
  ::barred(page, note, west);
}
