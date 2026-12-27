// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../../views.hpp"
#include "form.hpp"
#include "form.last.hpp"
#include "form.page.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using FORM::state;

constexpr STRING::Hot PREVIEW = "form.preview", RESET = "form.reset";
constexpr STRING::Hot CANCEL = "form.cancel", APPLY = "form.apply";

void previewed(GUI::Handle page) {
  if (!state().tries) {
    GUI::set(page, ::PREVIEW, GUI::Visibility{false});
    GUI::set(page, "form.preview.name", GUI::Visibility{false});
    return;
  }
  Flag &on = FORM::previewed();
  const Flag then = CELLS::ticked(page, ::PREVIEW, on);
  if (then != on) state().owed = true;
  on = then;
  CELLS::tick(page, ::PREVIEW, on);
}

void pulled(GUI::Handle page) {
  FORM::Standing &now = state();
  if (VALUES::GET::entered(FORM::NAME)) now.called = true;
  if (VALUES::turn(FORM::NAME, now.sheet, now.values) != VALUES::STILL)
    now.owed = true;
  if (VALUES::peek(FORM::NAME, now.sheet, now.values)) now.owed = true;
  VALUES::loosen(FORM::NAME, now.sheet);
  FORM::sift(page);
  if (now.values.acted != NONE) {
    FORM::pressed(now.sheet, now.values.acted)->act(now.values);
    now.owed = true;
  }
  ::previewed(page);
  if (GUI::GET::clicked(page, ::RESET)) FORM::reset();
  if (GUI::GET::clicked(page, ::APPLY)) now.called = true;
}

void turned() {
  const GUI::Handle page = FACE::GET::page(FORM::NAME);
  ::pulled(page);
  if (GUI::GET::clicked(page, ::CANCEL)) return RAISED::lower(FORM::NAME);
  FORM::turn();
}

auto leaving(RAISED::Leaving how) -> Flag {
  if (how == RAISED::OUTSIDE) return false;
  FORM::withdraw();
  return true;
}

auto stands() -> Flag { return RAISED::GET::stands(FORM::NAME); }

auto cancelled() -> Flag {
  if (!::stands()) return false;
  RAISED::lower(FORM::NAME);
  return true;
}

void lain(GFX::Pass &pass, const GFX::Viewport &) {
  VALUES::lay(pass, FORM::NAME, state().sheet, state().values);
}

const Flag filed =
  RAISED::offer(
    {.name = FORM::NAME,
     .panel = FORM::PANEL,
     .title = ::APPLY,
     .first = ::PREVIEW,
     .call = ::APPLY,
     .seat = RAISED::CANVAS,
     .hear = FORM::hear,
     .lets = true,
     .holds = true,
     .opened = FORM::opened,
     .turn = ::turned,
     .reaches = FORM::reaches,
     .under = ::lain,
     .leaving = ::leaving}) &&
  STEPS::offer(
    STEPS::Step{
      .name = FORM::NAME,
      .rank = STEPS::ACT,
      .stands = ::stands,
      .undo = ::cancelled,
      .undoable = [] { return false; }});

}  // namespace
