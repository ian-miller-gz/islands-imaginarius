// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "type.fonts.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::TYPING;
using LIST::FIELD;
using LIST::ROWS;
using LIST::standing;
namespace LETTERS = RECIPE::LETTERS;

void opened() {
  const GUI::Handle page = RAISED::GET::page();
  if (!standing().before) {
    standing().before = current();
    standing().tried = word(*current(), LETTERS::FAMILY);
  }
  GUI::set(page, FIELD, GUI::Text{standing().sought});
  LIST::seek(page);
  GUI::edit(page, FIELD);
}

void tried(GUI::Handle page) {
  const Whole row = GUI::GET::cursor(page, ROWS);
  if (row >= standing().found.size()) return;
  const String name = standing().found[row];
  if (name == standing().tried) return;
  standing().tried = name;
  family(name);
}

auto entered(GUI::Handle page) -> Flag {
  return GUI::GET::activated(page, ROWS) ||
         std::ranges::any_of(
           GUI::GET::events(page), [](const GUI::Event &event) {
             return event.kind == GUI::Event::COMMITTED && event.id == FIELD;
           });
}

void turned() {
  const GUI::Handle page = RAISED::GET::page();
  const String text = String(GUI::GET::text(page, FIELD));
  if (text != standing().sought || FONTS::book()->whole != standing().whole) {
    standing().sought = text;
    LIST::seek(page);
  }
  ::tried(page);
  if (::entered(page)) return RAISED::lower();
  if (!GUI::GET::seated(page)) GUI::edit(page, FIELD);
  LIST::lay(page);
}

void back() {
  const PICTURE::Rule before = std::exchange(standing(), {}).before;
  const PICTURE::Rule now = current();
  if (!before || !now) return;
  PICTURE::Rule rule = now;
  for (const auto one : {LETTERS::FAMILY, LETTERS::STYLE, LETTERS::PLACE}) {
    rule = LETTERS::said(rule, one, word(*before, one));
    next() = LETTERS::said(next(), one, word(*before, one));
  }
  if (*rule != *now) give(rule);
}

auto heard(const PHOTO::KEYS::Chord &struck, Flag) -> HEARING::Answer {
  if (struck.code != INPUT::KEYS::ESCAPE) return HEARING::PASSED;
  ::back();
  RAISED::lower();
  return HEARING::TAKEN;
}

auto left(RAISED::Leaving how) -> Flag {
  if (how == RAISED::ESCAPE) ::back();
  standing() = {};
  return true;
}

const Flag filed = RAISED::offer(
  {.name = LIST::NAME,
   .panel = "fonts.window",
   .title = "fonts.title",
   .first = FIELD,
   .hear = ::heard,
   .opened = ::opened,
   .turn = ::turned,
   .leaving = ::left});

}  // namespace

auto PHOTO::VIEWS::TYPING::LIST::standing() -> Standing & {
  static Standing one;
  return one;
}
