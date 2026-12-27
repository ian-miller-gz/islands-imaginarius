// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "values.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace NATIVE = INPUT::KEYS;

constexpr STRING::Hot NAME = "values";

constexpr std::pair<NATIVE::Action, Integer> TURNS[] = {
  {NATIVE::UP, 1},
  {NATIVE::DOWN, -1},
  {NATIVE::PRIOR, 10},
  {NATIVE::NEXT, -10}};

constexpr Integer TENFOLD = 10;

auto heard(const KEYS::Chord &struck, Flag) -> HEARING::Answer {
  if (VALUES::typing().id.empty()) return HEARING::PASSED;
  if (struck.code == NATIVE::ESCAPE) VALUES::typing() = {};
  for (const auto &[action, turns] : ::TURNS)
    if (action == struck.action) {
      const Flag tens = struck.shift && turns * turns == 1;
      VALUES::typing().turns = tens ? turns * ::TENFOLD : turns;
      return HEARING::TAKEN;
    }
  return HEARING::PASSED;
}

auto next(const SHEET::Sheet &sheet, const String &from) -> STRING::Hot {
  Vector<STRING::Hot> cells;
  const auto cell = [&](const SHEET::Field &field, STRING::Hot end) {
    cells.push_back(VALUES::kept(String(sheet.name) + "." + field.id + end));
  };
  for (const SHEET::Field &field : sheet.fields) {
    if (field.kind == SHEET::NUMBER) cell(field, "");
    if (field.kind != SHEET::CURVE) continue;
    cell(field, ".input");
    cell(field, ".output");
  }
  const auto at =
    std::ranges::find(cells, from, [](STRING::Hot id) { return String(id); });
  if (at == cells.end()) return "";
  return at + 1 == cells.end() ? cells.front() : at[1];
}

void opened(GUI::Handle page, STRING::Hot cell) {
  GUI::edit(page, cell);
  const Whole size = String(GUI::GET::text(page, cell)).size();
  GUI::set(page, cell, GUI::Caret{size, 0});
}

const Flag filed = HEARING::offer(
  HEARING::Gate{.name = ::NAME, .rank = HEARING::CELL, .hear = ::heard});

}  // namespace

auto PHOTO::VIEWS::VALUES::typing() -> Typing & {
  static Typing now;
  return now;
}

void PHOTO::VIEWS::VALUES::loosen(STRING::Hot name, const SHEET::Sheet &sheet) {
  const GUI::Handle page = FACE::GET::page(name);
  const String open = String(GUI::GET::editing(page));
  const Flag own = typing().page == name;
  const Typing last = own ? std::exchange(typing(), {}) : Typing{};
  if (GUI::GET::held(page)) return;
  if (!GUI::GET::seated(page) && !open.empty()) {
    const Flag walked =
      last.page == name && !last.id.empty() && last.id != open;
    ::opened(page, walked ? ::next(sheet, last.id) : "");
  }
  if (!GUI::GET::seated(page)) return;
  const String now = String(GUI::GET::editing(page));
  const Flag same = last.page == name && last.id == now;
  const String text = String(GUI::GET::text(page, now.c_str()));
  typing() = {name, now, 0, same ? last.text : text};
}

auto PHOTO::VIEWS::VALUES::GET::entered(STRING::Hot name) -> Flag {
  const GUI::Handle page = FACE::GET::page(name);
  if (typing().turns != 0 || GUI::GET::seated(page)) return false;
  const STRING::Cold open = GUI::GET::editing(page);
  return std::ranges::any_of(
    GUI::GET::events(page), [&](const GUI::Event &event) {
      return event.kind == GUI::Event::COMMITTED && event.id == open;
    });
}
