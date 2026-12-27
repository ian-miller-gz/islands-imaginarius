// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.steps.hpp"
#include "raised.menu.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::MENU;
namespace NATIVE = INPUT::KEYS;

auto across(NATIVE::Action way) -> Flag {
  if (way == NATIVE::LEFT && stands(SECOND)) {
    clear(SECOND);
    return true;
  }
  const Flag there = stands(SECOND);
  if (way != NATIVE::RIGHT || (there && state(SECOND).lit)) return false;
  if (!there && (!state(FIRST).lit || !lead(state(FIRST).cursor))) return false;
  light();
  return true;
}

auto heard(const KEYS::Chord &struck, Flag repeated) -> HEARING::Answer {
  static const KEYS::Row OUT = {.chord = {.code = NATIVE::ESCAPE}};
  if (!stands(FIRST)) return HEARING::PASSED;
  still();
  if (!repeated && KEYS::met(OUT, struck)) STEPS::escape();
  const Flag sideways =
    struck.action == NATIVE::LEFT || struck.action == NATIVE::RIGHT;
  return sideways && !::across(struck.action) ? HEARING::PASSED
                                              : HEARING::TAKEN;
}

auto escaped() -> Flag {
  if (!stands(FIRST)) return false;
  stands(SECOND) ? clear(SECOND) : lower();
  return true;
}

auto placed(STRING::Hot page) -> GFX::Viewport {
  return ROOM::placed(
    box(std::string_view(page) == PAGES[FIRST] ? FIRST : SECOND));
}

auto offered(Level level, Whole rank, STRING::Hot plate) -> Flag {
  return FACE::offer(
    FACE::Page{
      .name = PAGES[level],
      .layout = PAGES[level],
      .rank = rank,
      .panel = plate,
      .seat = ::placed});
}

const Flag filed =
  HEARING::offer(
    HEARING::Gate{
      .name = PAGES[FIRST], .rank = HEARING::MENU, .hear = ::heard}) &&
  STEPS::offer(
    STEPS::Step{
      .name = PAGES[FIRST], .rank = STEPS::WINDOW, .escape = ::escaped}) &&
  ::offered(FIRST, FACE::MENU, "menu.plate") &&
  ::offered(SECOND, FACE::SUBMENU, "submenu.plate");

}  // namespace
