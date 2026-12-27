// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../views.steps.hpp"
#include "raised.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using HEARING::Answer;

constexpr STRING::Hot NAME = "window";

void begun() { GUI::edit(RAISED::GET::page(), RAISED::window()->first, false); }

void left() { static_cast<void>(RAISED::leave(RAISED::ESCAPE)); }

struct Own {
  KEYS::Row row;
  void (*act)() = nullptr;
};
const Own OWN[] = {
  {{.chord = {.code = INPUT::KEYS::TAB}}, ::begun},
  {{.chord = {.code = INPUT::KEYS::ESCAPE}}, ::left},
  {{.chord = {.action = INPUT::KEYS::ENTER}}, STEPS::enter}};

auto heard(const KEYS::Chord &struck, Flag repeated) -> Answer {
  const RAISED::Level level = RAISED::top();
  const RAISED::Window *stands = RAISED::window(level);
  if (stands == nullptr) return HEARING::PASSED;
  if (stands->hear != nullptr && stands->hear(struck, repeated))
    return HEARING::TAKEN;
  if (RAISED::window(level) == nullptr) return ::heard(struck, repeated);
  for (const Own &own : ::OWN) {
    if (!KEYS::met(own.row, struck)) continue;
    if (!repeated) own.act();
    return HEARING::TAKEN;
  }
  if (!stands->lets) return HEARING::TAKEN;
  const RAISED::Window *held = RAISED::window(RAISED::UNDER);
  const Flag asked = held != nullptr && held != stands && held->hear != nullptr;
  return asked ? held->hear(struck, repeated) : HEARING::PASSED;
}

auto escaped() -> Flag {
  return RAISED::window() != nullptr && (::left(), true);
}

auto entered() -> Flag {
  const RAISED::Window *stands = RAISED::window();
  if (stands == nullptr) return false;
  if (*stands->call == '\0') return !stands->lets;
  RAISED::press(RAISED::GET::page(), stands->call);
  return true;
}

const Flag filed =
  HEARING::offer(
    HEARING::Gate{.name = ::NAME, .rank = HEARING::WINDOW, .hear = ::heard}) &&
  STEPS::offer(
    STEPS::Step{
      .name = ::NAME,
      .rank = STEPS::WINDOW,
      .escape = ::escaped,
      .enter = ::entered});

}  // namespace

void PHOTO::VIEWS::RAISED::press(GUI::Handle page, STRING::Hot button) {
  GUI::edit(page, button, false);
  GUI::key(page, {.action = INPUT::KEYS::ENTER});
  GUI::edit(page, "");
}

void PHOTO::VIEWS::RAISED::close() {
  for (const FACE::Page &page : FACE::GET::pages())
    GUI::edit(FACE::GET::page(page.name), "");
}
