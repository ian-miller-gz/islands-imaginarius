// SPDX-License-Identifier: AGPL-3.0-or-later
#include "find.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace FIND = PHOTO::VIEWS::FIND;

constexpr Whole AFTER = 910, FIRST = 10;
constexpr STRING::Hot NAME = "bar.find.name", STRUCK = "bar.find.struck";
constexpr STRING::Hot ACT = "Find";
constexpr Float WORDED = 100.0f;

void raised() { FIND::raise(); }

auto stands() -> Flag { return String(RAISED::GET::standing()) == FIND::NAME; }

auto heard() -> Flag {
  ::raised();
  return true;
}

void pressed(GUI::Handle page) {
  if (!GUI::GET::clicked(page, FIND::DOOR.id)) return;
  if (FACE::GET::over() != page) return;
  if (::stands()) return RAISED::lower();
  ::raised();
}

void turned() {
  const GUI::Handle page = FACE::GET::page(FIND::DOOR.page);
  const ROOM::Box &box = ROOM::GET::plan().find;
  const STRING::Hot door = FIND::DOOR.id;
  ::pressed(page);
  GUI::set(page, door, GUI::Visibility{box.w > 0.0f});
  if (box.w <= 0.0f) return;
  GUI::set(page, door, GUI::Position{box.x, box.y});
  GUI::set(page, door, GUI::Extent{box.w, box.h});
  GUI::set(page, door, GUI::Style{::stands() ? "selected" : "paper"});
  for (const STRING::Hot part : {::NAME, ::STRUCK})
    GUI::set(page, part, GUI::Visibility{box.w >= ::WORDED});
  GUI::set(page, ::STRUCK, GUI::Text{HEARING::spelled("Program", ::ACT)});
}

const Flag filed =
  VIEWS::offer(
    Turn{
      .name = "bar.find", .stage = TURN, .rank = ::AFTER, .turn = ::turned}) &&
  HEARING::offer(
    HEARING::Act{
      {.area = "Program",
       .act = ::ACT,
       .chord = {.code = 'F', .control = true}},
      ::heard}) &&
  MENU::offer(
    MENU::Row{
      .menu = "help",
      .id = "help.find",
      .rank = ::FIRST,
      .act = ::raised,
      .key = ::ACT});

}  // namespace
