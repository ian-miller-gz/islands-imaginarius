// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include "find.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace FIND = PHOTO::VIEWS::FIND;
using FIND::FIELD;
using FIND::ROWS;

void sought(GUI::Handle page) {
  FIND::seek();
  const Whole count = FIND::standing().found.size();
  GUI::set(page, ROWS, GUI::Rows{count});
  GUI::set(page, ROWS, GUI::Scroll{0});
  GUI::set(page, ROWS, GUI::Cursor{count == 0 ? GUI::Cursor::NONE : 0});
  FIND::lay(page);
}

void opened() {
  const GUI::Handle page = RAISED::GET::page();
  const String &text = FIND::standing().sought;
  GUI::set(page, FIELD, GUI::Text{text});
  GUI::set(page, FIELD, GUI::Caret{text.size(), text.size()});
  ::sought(page);
  GUI::edit(page, FIELD);
}

auto entered(GUI::Handle page) -> Flag {
  const Flag typed =
    std::ranges::any_of(GUI::GET::events(page), [](const GUI::Event &event) {
      return event.kind == GUI::Event::COMMITTED &&
             std::string_view(event.id) == FIELD;
    });
  return GUI::GET::activated(page, ROWS) || typed;
}

auto called(GUI::Handle page) -> Flag {
  const INPUT::KEYS::Event chord = GUI::GET::passed(page);
  return chord.control && (chord.codepoint == 'F' || chord.codepoint == 'f');
}

void turned() {
  const GUI::Handle page = RAISED::GET::page();
  const String text = String(GUI::GET::text(page, FIELD));
  if (text != FIND::standing().sought) {
    FIND::standing().sought = text;
    ::sought(page);
  }
  if (::called(page)) return RAISED::lower();
  if (::entered(page)) FIND::take(GUI::GET::cursor(page, ROWS));
  if (String(RAISED::GET::standing()) != FIND::NAME) return;
  if (!GUI::GET::seated(page)) GUI::edit(page, FIELD);
  FIND::lay(page);
}

auto heard(const KEYS::Chord &struck, Flag) -> HEARING::Answer {
  if (struck.code != INPUT::KEYS::ESCAPE) return HEARING::PASSED;
  RAISED::lower();
  return HEARING::TAKEN;
}

auto left(RAISED::Leaving) -> Flag {
  FIND::standing() = {};
  return true;
}

const Flag filed = RAISED::offer(
  {.name = FIND::NAME,
   .panel = "find.window",
   .title = "find.title",
   .first = FIELD,
   .hear = ::heard,
   .opened = ::opened,
   .turn = ::turned,
   .leaving = ::left});

}  // namespace

void PHOTO::VIEWS::FIND::raise(const String &sought) {
  RAISED::lower();
  standing().sought = sought;
  RAISED::raise(NAME, DOOR);
}
