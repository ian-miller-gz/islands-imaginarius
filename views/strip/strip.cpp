// SPDX-License-Identifier: AGPL-3.0-or-later
#include "strip.hpp"

#include <algorithm>
#include <format>

#include "../../tools.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr Whole SHOWN = 120;

auto placed() -> GFX::Viewport { return ROOM::placed(ROOM::GET::plan().strip); }

void pressed() { STRIP::press(FACE::GET::page(STRIP::PAGE)); }

void shown() {
  if (ROOM::GET::plan().strip.w <= 0.0f) return;
  const GUI::Handle page = FACE::GET::page(STRIP::PAGE);
  STRIP::colours(page);
  STRIP::quick(page);
  STRIP::dress(page);
}

const Flag filed =
  VIEWS::offer(Turn{.name = STRIP::PAGE, .stage = TURN, .turn = ::pressed}) &&
  VIEWS::offer(
    Turn{
      .name = STRIP::PAGE, .stage = TURN, .rank = ::SHOWN, .turn = ::shown}) &&
  FACE::offer(
    FACE::Page{
      .name = STRIP::PAGE,
      .layout = STRIP::PAGE,
      .rank = FACE::STRIP,
      .place = ::placed,
      .panel = STRIP::GROUND});

}  // namespace

auto PHOTO::VIEWS::STRIP::button(Whole slot) -> String {
  return std::format("{}.{}", PAGE, slot);
}

auto PHOTO::VIEWS::STRIP::slot(const String &id) -> Whole {
  for (Whole slot = 0; slot < TOOLS::SLOTS::COUNT; ++slot)
    if (id == button(slot)) return slot;
  return NONE;
}

void PHOTO::VIEWS::STRIP::style(
  GUI::Handle page, const String &id, Flag hand, Flag idle) {
  const STRING::Hot style = idle ? "idle" : hand ? "hand" : "entry";
  const GFX::Color ink = GUI::GET::style(page, idle ? "idle" : "entry").edge;
  GUI::set(page, id.c_str(), GUI::Style{style});
  for (const STRING::Hot mark : {".mark", ".more"})
    GUI::set(page, (id + mark).c_str(), ink);
}
