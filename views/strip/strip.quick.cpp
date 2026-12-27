// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../views.quick.hpp"
#include "strip.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot BUTTON = "strip.quick", MARK = "strip.quick.mark";

}  // namespace

void PHOTO::VIEWS::STRIP::quick(GUI::Handle page) {
  const Whole front = SESSION::DOCUMENTS::GET::front();
  if (GUI::GET::clicked(page, ::BUTTON) && !STEPS::GET::standing())
    QUICK::turn(front);
  const Flag stands = QUICK::GET::standing(front);
  const STRING::Hot style = front == 0 ? "idle" : stands ? "selected" : "entry";
  GUI::set(page, ::BUTTON, GUI::Style{style});
  GUI::set(page, ::MARK, GUI::GET::style(page, style).edge);
}
