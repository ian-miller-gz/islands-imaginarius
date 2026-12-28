// SPDX-License-Identifier: AGPL-3.0-or-later
#include "colour.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

struct Pull {
  Flag stands = false, deaf = false;
  COLOUR::Mark before;
};
Pull pull;

String standing;
String done;
Flag forsaken = false;

auto shut(GUI::Handle page, const String &id) -> Flag {
  return !GUI::GET::seated(page) || GUI::GET::editing(page) != id;
}

}  // namespace

void PHOTO::VIEWS::COLOUR::hold(GUI::Handle page) {
  if (GUI::GET::held(page) && !::pull.stands)
    ::pull = {true, false, GET::now()};
}

auto PHOTO::VIEWS::COLOUR::drop() -> Flag {
  if (!::pull.stands || ::pull.deaf) return false;
  ::pull.deaf = true;
  back(::pull.before);
  return true;
}

auto PHOTO::VIEWS::COLOUR::deaf() -> Flag {
  return ::pull.stands && ::pull.deaf;
}

auto PHOTO::VIEWS::COLOUR::typed(GUI::Handle page, STRING::Hot id) -> Flag {
  if (GUI::GET::committed(page, id)) {
    ::done = id;
    return true;
  }
  return ::standing == id && !::forsaken && ::shut(page, id);
}

void PHOTO::VIEWS::COLOUR::note(GUI::Handle page) {
  const String id = String(GUI::GET::editing(page));
  const Flag stands = GUI::GET::seated(page) && !id.empty() && id != ::done;
  if (stands && id != ::standing)
    GUI::set(
      page, id.c_str(), GUI::Caret{GUI::GET::text(page, id.c_str()).size(), 0});
  ::standing = stands ? id : String();
  ::forsaken = false;
  ::done.clear();
  if (!GUI::GET::held(page)) ::pull.stands = false;
}

void PHOTO::VIEWS::COLOUR::forsake() { ::forsaken = true; }
