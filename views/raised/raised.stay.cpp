// SPDX-License-Identifier: AGPL-3.0-or-later
#include "raised.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

struct Kept {
  STRING::Hot page = "";
  String id;
  Whole rows = 0, first = 0, cursor = 0;
};
Vector<Kept> lists;

void left() {
  ::lists.clear();
  for (const RAISED::Level level : {RAISED::UNDER, RAISED::OVER}) {
    const GUI::Handle page = RAISED::page(level);
    if (page == GUI::NONE) continue;
    GUI::edit(page, "");
    const STRING::Hot name = RAISED::state(level).name;
    for (const String &id : FACE::GET::lists(name))
      ::lists.push_back(
        {name, id, GUI::GET::rows(page, id.c_str()),
         GUI::GET::first(page, id.c_str()),
         GUI::GET::cursor(page, id.c_str())});
  }
}

void stood() {
  RAISED::settle();
  for (const RAISED::Level level : {RAISED::UNDER, RAISED::OVER}) {
    const RAISED::Window *stands = RAISED::window(level);
    if (stands != nullptr && stands->opened != nullptr) stands->opened();
  }
  for (const Kept &one : ::lists) {
    const GUI::Handle page = FACE::GET::page(one.page);
    const STRING::Hot id = one.id.c_str();
    if (GUI::GET::rows(page, id) == 0) GUI::set(page, id, GUI::Rows{one.rows});
    GUI::set(page, id, GUI::Cursor{one.cursor});
    GUI::set(page, id, GUI::Scroll{one.first});
  }
}

const Flag filed = FACE::offer(
  FACE::Stay{.name = RAISED::PLATE, .left = ::left, .stood = ::stood});

}  // namespace
