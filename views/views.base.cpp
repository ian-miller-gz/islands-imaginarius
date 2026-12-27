// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.face.hpp"
#include "views.frame.hpp"
#include "views.room.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using ROOM::Box;

constexpr STRING::Hot BASE = "photo", SIDE = "column.side";
constexpr Whole LAST = 900;

struct Mark {
  STRING::Hot id = "";
  Whole place = 0;
  Flag few = false;
};
constexpr Mark MARKS[] = {{"door.open", 0},       {"door.save", 1},
                          {"door.undo", 2, true}, {"door.redo", 3, true},
                          {"door.export", 4},     {"door.settings", 5, true}};
constexpr Whole ALL = 6, FEW = 3;
constexpr Float PITCH = 36.0f;

void seated(GUI::Handle page, STRING::Hot id, const Box &box) {
  const Flag stands = box.w > 0.0f && box.h > 0.0f;
  GUI::set(page, id, GUI::Visibility{stands});
  if (!stands) return;
  GUI::set(page, id, GUI::Position{box.x, box.y});
  GUI::set(page, id, GUI::Extent{box.w, box.h});
}

void marked(GUI::Handle page, const Box &doors) {
  const Flag all = doors.w >= ::PITCH * Float(::ALL - 1);
  Whole next = 0;
  for (const auto &[id, place, few] : ::MARKS) {
    const Flag stands = all || (few && next < ::FEW);
    GUI::set(page, id, GUI::Visibility{stands});
    if (!stands) continue;
    const Whole at = all ? place : next++;
    GUI::set(page, id, GUI::Position{::PITCH * Float(at), 0.0f});
  }
}

void turned() {
  const GUI::Handle page = FACE::GET::page(::BASE);
  const ROOM::Plan &plan = ROOM::GET::plan();
  ::seated(page, "words", plan.words);
  ::seated(page, "doors", plan.doors);
  ::seated(page, "foot", plan.foot);
  ::marked(page, plan.doors);
  const Box &column = plan.column;
  const Float gap = column.w > 0.0f ? ROOM::AIR : 0.0f;
  ::seated(page, ::SIDE, {column.x - ROOM::AIR, column.y, gap, column.h});
}

const Flag filed =
  FACE::offer(FACE::Page{.name = ::BASE, .layout = ::BASE}) &&
  VIEWS::offer(
    Turn{.name = "base", .stage = TURN, .rank = ::LAST, .turn = ::turned});

}  // namespace
