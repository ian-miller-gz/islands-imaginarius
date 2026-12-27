// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../text.hpp"
#include "bar.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using MENU::Row;

constexpr STRING::Hot ABOUT = "about";

void hidden() { ROOM::hide(!ROOM::GET::kept().bare); }

auto bare() -> Flag { return ROOM::GET::kept().bare; }

auto normal() -> Flag { return ROOM::GET::kept().mode == ROOM::NORMAL; }

void turned() {
  ROOM::turn(ROOM::GET::kept().mode + 1);
  if (!::normal()) FOOT::note(FOOT::TOLD, "note.mode");
}

void settings() { RAISED::raise(SETTINGS::NAME, SETTINGS::DOOR); }

void shortcuts() { SETTINGS::raise(SETTINGS::SHORTCUTS); }

void about() {
  QUESTION::raise(
    ::ABOUT,
    {.text = PHOTO::TEXT::get("about.text"),
     .answers = {PHOTO::TEXT::get("about.close")}},
    BAR::at("help"));
}

const Row ROWS[] = {
  {"edit", "edit.undo", 10, STEPS::undo, STEPS::GET::undoable, nullptr, "Undo"},
  {"edit", "edit.redo", 20, STEPS::redo, STEPS::GET::redoable, nullptr, "Redo"},
  {"edit", "edit.settings", 410, ::settings, nullptr, nullptr, "Settings"},
  {"view", "view.mode", 330, ::turned, nullptr, nullptr, "Screen mode"},
  {"window", "window.hide", 110, ::hidden, ::normal, ::bare, "Hide panels"},
  {"window", "window.reset", 120, DOCK::reset},
  {"help", "help.shortcuts", 20, ::shortcuts, nullptr, nullptr, "Shortcuts"},
  {"help", "help.about", 210, ::about}};

const Flag filed =
  std::ranges::all_of(::ROWS, [](const Row &row) { return MENU::offer(row); });

}  // namespace
