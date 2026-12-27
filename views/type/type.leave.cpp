// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../views.face.sheets.hpp"
#include "type.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

Flag before = false;

auto stands() -> Flag {
  return *RAISED::GET::standing() != '\0' &&
         std::string_view(RAISED::GET::at().page) == OPTIONS::NAME;
}

auto walks(GUI::Handle page) -> Flag {
  const Vector<GUI::Event> &events = GUI::GET::events(page);
  return std::ranges::any_of(events, [](const GUI::Event &event) {
    return event.kind == GUI::Event::PRESSED &&
           (event.id == "door.undo" || event.id == "door.redo");
  });
}

auto spares(const FACE::Sheet &sheet) -> Flag {
  if (sheet.page.rank >= FACE::MENU || ::walks(sheet.handle)) return true;
  const GUI::Handle page = sheet.handle;
  for (Whole region = 0; region < SPLIT::REGIONS; ++region)
    if (page == SPLIT::GET::page(region)) return true;
  if (page == FACE::GET::page(OPTIONS::NAME)) return true;
  return ::before || ::stands();
}

void turned() {
  for (const FACE::Sheet &sheet : FACE::sheets())
    if (sheet.shown && GUI::GET::pressed(sheet.handle) && !::spares(sheet))
      TYPING::end(true);
  ::before = ::stands();
}

const Flag filed =
  VIEWS::offer(Turn{.name = "type.leave", .stage = TURN, .turn = ::turned});

}  // namespace
