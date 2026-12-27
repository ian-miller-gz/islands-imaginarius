// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include <island/gui/dialog.hpp>

#include "../views.frame.hpp"
#include "raised.internal.hpp"
#include "raised.menu.internal.hpp"
#include "raised.question.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

String page, panel;
GUI::Handle ours = GUI::NONE;
Flag down = false;

auto windowed(GUI::Position at) -> STRING::Hot {
  for (const RAISED::Level level : {RAISED::OVER, RAISED::UNDER}) {
    const auto &[name, hung, pulled, leaves, title] = RAISED::state(level);
    if (RAISED::window(level) == nullptr || !RAISED::holds(hung.box, at))
      continue;
    const Flag head = at.y < hung.box.y + RAISED::HEAD;
    return head ? RAISED::PLATES[level] : name;
  }
  return "";
}

auto questioned(GUI::Position at) -> Flag {
  if (*QUESTION::GET::standing() == '\0') return false;
  if (RAISED::holds(QUESTION::box(), at)) return true;
  return RAISED::window() != nullptr && at.y >= ROOM::GET::under();
}

auto kept(GUI::Position at) -> Flag {
  const RAISED::Window *held = RAISED::window(RAISED::UNDER);
  return held != nullptr && held->reaches != nullptr && !held->reaches(at);
}

auto claimant(GUI::Position at) -> STRING::Hot {
  if (HEARING::GET::given() || GUI::DIALOG::GET::active()) return "";
  if (::questioned(at)) return QUESTION::PAGE;
  if (const STRING::Hot menu = MENU::over(at); *menu != '\0') return menu;
  const STRING::Hot window = ::windowed(at);
  if (*window != '\0') return window;
  if (::kept(at)) return RAISED::state(RAISED::UNDER).name;
  const RAISED::Control rests = {::page.c_str(), ::panel.c_str()};
  return RAISED::holds(RAISED::box(rests), at) ? rests.page : "";
}

void claimed(GUI::Handle wanted) {
  const GUI::Handle stands = GUI::GET::claimed();
  if (stands != GUI::NONE && stands != ::ours) {
    ::ours = GUI::NONE;
    return;
  }
  if (stands != GUI::NONE && ::ours != wanted) GUI::claim(::ours, false);
  ::ours = wanted;
  if (wanted != GUI::NONE) GUI::claim(wanted, true);
}

void turned() {
  const INPUT::Pointer &pointer = INPUT::GET::pointer();
  const Flag pulls = ::down && !pointer.rose.on;
  ::down = pointer.left || pointer.middle || pointer.right;
  if (pulls) return;
  const Flag rose = pointer.rose.on;
  const ROOM::Box at = ROOM::boxed(
    {rose ? pointer.rose.x : pointer.x, rose ? pointer.rose.y : pointer.y, 0.0f,
     0.0f});
  ::claimed(FACE::GET::page(::claimant({at.x, at.y})));
}

const Flag filed =
  VIEWS::offer(Turn{.name = "raised.pointer", .stage = HEAD, .turn = ::turned});

}  // namespace

void PHOTO::VIEWS::RAISED::rest(STRING::Hot page, STRING::Hot panel) {
  ::page = page;
  ::panel = panel;
}
