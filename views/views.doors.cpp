// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include "raised/raised.menu.watch.hpp"
#include "views.face.hpp"
#include "views.frame.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot BASE = "photo";

struct Door {
  STRING::Hot button = "", mark = "", row = "";
};
constexpr Door DOORS[] = {
  {"door.open", "door.open.mark", "file.open"},
  {"door.save", "door.save.mark", "file.save"},
  {"door.undo", "door.undo.mark", "edit.undo"},
  {"door.redo", "door.redo.mark", "edit.redo"},
  {"door.export", "door.export.mark", "file.export"},
  {"door.settings", "door.settings.mark", "edit.settings"}};

auto found(const Door &door) -> const MENU::Row * {
  const Vector<MENU::Row> &rows = MENU::GET::filed();
  const auto at = std::ranges::find_if(rows, [&](const MENU::Row &row) {
    return std::string_view(row.id) == door.row;
  });
  return at == rows.end() ? nullptr : &*at;
}

void dressed(GUI::Handle page, const Door &door, Flag able) {
  GUI::set(page, door.button, GUI::Style{able ? "door" : "idle"});
  GUI::set(page, door.mark, GUI::GET::style(page, able ? "door" : "idle").edge);
}

void turned() {
  const GUI::Handle page = FACE::GET::page(::BASE);
  const Flag ours = FACE::GET::over() == page;
  for (const Door &door : ::DOORS) {
    const MENU::Row *row = ::found(door);
    const Flag able = row != nullptr && (row->able == nullptr || row->able());
    const Flag clicked = GUI::GET::clicked(page, door.button);
    if (clicked && ours && able) MENU::act(*row);
    ::dressed(page, door, able);
  }
}

const Flag filed =
  VIEWS::offer(Turn{.name = "doors", .stage = TURN, .turn = ::turned});

}  // namespace
