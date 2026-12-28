// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "resize.hpp"

namespace {
using namespace PHOTO;

GUI::Handle page = GUI::NONE;
String standing;

auto editing(GUI::Handle page) -> String {
  return GUI::GET::seated(page) ? String(GUI::GET::editing(page)) : String();
}

auto taken(GUI::Handle page, const String &id) -> Flag {
  return std::ranges::any_of(
    GUI::GET::events(page), [&](const GUI::Event &event) {
      return event.kind == GUI::Event::COMMITTED && event.id == id;
    });
}

void reached(GUI::Handle page) {
  const String now = String(GUI::GET::editing(page));
  if (now.empty() || GUI::GET::seated(page) || GUI::GET::held(page)) return;
  if (GUI::GET::dial(page, now.c_str()).most <= 0.0f) return;
  if (!::taken(page, now)) VIEWS::RESIZE::seat(page, now.c_str());
}

}  // namespace

auto PHOTO::VIEWS::RESIZE::typed(GUI::Handle page, STRING::Hot id) -> Flag {
  if (GUI::GET::committed(page, id) || ::editing(page) == id) return true;
  return ::page == page && ::standing == id && ::editing(page) != id;
}

auto PHOTO::VIEWS::RESIZE::entered(GUI::Handle page) -> Flag {
  return !GUI::GET::seated(page) &&
         ::taken(page, String(GUI::GET::editing(page)));
}

void PHOTO::VIEWS::RESIZE::note(GUI::Handle page) {
  ::reached(page);
  ::page = page;
  ::standing = ::editing(page);
  if (::taken(page, ::standing)) ::standing.clear();
}

void PHOTO::VIEWS::RESIZE::seat(GUI::Handle page, STRING::Hot id) {
  GUI::edit(page, id);
  GUI::set(page, id, GUI::Caret{GUI::GET::text(page, id).size(), 0});
}
