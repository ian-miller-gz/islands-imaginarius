// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.face.sheets.hpp"
#include "views.frame.hpp"
#include "views.steps.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

GUI::Handle opened = GUI::NONE;

void noted() { ::opened = FACE::GET::open(); }

auto walked() -> GUI::Handle {
  if (FACE::GET::raised() != GUI::NONE) return GUI::NONE;
  for (const FACE::Sheet &sheet : FACE::sheets())
    if (sheet.shown && !GUI::GET::editing(sheet.handle).empty())
      return sheet.handle;
  return GUI::NONE;
}

auto closed() -> Flag {
  GUI::Handle page = ::opened == GUI::NONE ? FACE::GET::open() : ::opened;
  if (page == GUI::NONE) page = ::walked();
  if (page == GUI::NONE || GUI::GET::editing(page).empty()) return false;
  return GUI::edit(page, "") == 0;
}

const Flag filed =
  VIEWS::offer(Turn{.name = "cell", .stage = AFTER, .turn = ::noted}) &&
  STEPS::offer(
    STEPS::Step{.name = "cell", .rank = STEPS::CELL, .escape = ::closed});

}  // namespace
