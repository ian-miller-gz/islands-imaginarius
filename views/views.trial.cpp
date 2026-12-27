// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../session.hpp"
#include "../work.hpp"
#include "views.form.hpp"
#include "views.frame.hpp"
#include "views.steps.hpp"
#include "views.surface.hpp"
#include "views.trial.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using TRIAL::state;
namespace DOCUMENTS = SESSION::DOCUMENTS;

void told(const DOCUMENTS::Told &told) {
  if (told.document == state().document && !state().landed)
    static_cast<void>(TRIAL::drop());
}

void closed(Whole document) {
  if (document == state().document) static_cast<void>(TRIAL::drop());
}

const Flag filed =
  DOCUMENTS::offer({.name = TRIAL::NAME, .told = ::told, .closed = ::closed}) &&
  STEPS::offer(
    STEPS::Step{
      .name = TRIAL::NAME,
      .rank = STEPS::ACT,
      .escape = TRIAL::drop,
      .stands = TRIAL::GET::standing,
      .undoable = [] { return *FORM::GET::standing() == '\0'; },
      .ends = true});

}  // namespace

auto PHOTO::VIEWS::TRIAL::state() -> Standing & {
  static Standing one;
  return one;
}

auto PHOTO::VIEWS::TRIAL::open(Whole document, STRING::Hot whose, Flag drawn)
  -> Answer {
  if (!DOCUMENTS::GET::stands(document)) return REFUSED;
  if (GET::standing() || *SURFACE::GET::trial(document) != '\0') return WAIT;
  if (WORK::ACTS::GET::busy(document) || !DOCUMENTS::ready(document))
    return WAIT;
  if (drawn && !DOCUMENTS::free(document)) return REFUSED;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  state() = {
    .document = document, .whose = whose, .before = picture, .shown = picture};
  static_cast<void>(SURFACE::show(document, NAME, picture));
  return OPEN;
}

auto PHOTO::VIEWS::TRIAL::drop() -> Flag {
  if (!GET::standing()) return false;
  const Standing last = std::exchange(state(), {});
  halt();
  SURFACE::back(last.document, NAME);
  if (last.landing) static_cast<void>(WORK::ACTS::halt(last.document));
  return true;
}

auto PHOTO::VIEWS::TRIAL::GET::standing() -> Flag {
  return state().document != 0;
}

auto PHOTO::VIEWS::TRIAL::GET::whose() -> STRING::Hot { return state().whose; }

auto PHOTO::VIEWS::TRIAL::GET::document() -> Whole { return state().document; }

auto PHOTO::VIEWS::TRIAL::GET::landing() -> Flag { return state().landing; }

auto PHOTO::VIEWS::TRIAL::GET::shown(Whole region) -> const PICTURE::Picture & {
  const Standing &now = state();
  const Flag made = region < now.views.size() && now.views[region].asked != 0;
  return made ? now.views[region].picture : now.shown;
}

auto PHOTO::VIEWS::TRIAL::GET::before() -> const PICTURE::Picture & {
  return state().before;
}
