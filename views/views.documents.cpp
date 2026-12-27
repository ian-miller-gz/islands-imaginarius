// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../session.hpp"
#include "../work.hpp"
#include "views.foot.hpp"
#include "views.steps.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "documents";
constexpr STRING::Hot HIDDEN = "note.hidden", LOCKED = "note.locked";
constexpr STRING::Hot BARE = "note.bare", MADE = "note.rasterize";
constexpr STRING::Hot GROUPED = "note.bare.group", LETTERED = "note.lettered";
constexpr STRING::Hot FILLED = "note.filled";

auto front() -> Whole { return DOCUMENTS::GET::front(); }

auto history() -> const HISTORY::History & {
  return DOCUMENTS::GET::document(::front()).history;
}

auto why(const PICTURE::Picture &picture, const PICTURE::Bar &bar)
  -> STRING::Hot {
  if (!bar.made) return bar.hidden ? ::HIDDEN : ::LOCKED;
  const PICTURE::Form form = PICTURE::layer(picture, bar.layer).form;
  if (form == PICTURE::GROUP) return ::GROUPED;
  if (form == PICTURE::ADJUSTMENT) return ::BARE;
  if (form == PICTURE::FILL) return ::FILLED;
  return form == PICTURE::TYPE ? ::LETTERED : ::MADE;
}

void refused(Whole document, const PICTURE::Bar &bar) {
  FOOT::note(FOOT::TOLD, ::why(DOCUMENTS::GET::picture(document), bar));
}

const Flag filed =
  DOCUMENTS::offer({.name = ::NAME, .refused = ::refused}) &&
  STEPS::offer(
    STEPS::Walk{
      .undo = [] { return DOCUMENTS::undo(::front()); },
      .redo = [] { return DOCUMENTS::redo(::front()); },
      .undoable = [] { return HISTORY::undoable(::history()); },
      .redoable = [] { return HISTORY::redoable(::history()); },
      .to = [](Whole done) { return DOCUMENTS::walk(::front(), done); }}) &&
  STEPS::offer(
    STEPS::Step{
      .name = ::NAME,
      .rank = STEPS::ACT,
      .escape = [] { return WORK::ACTS::halt(::front()); },
      .stands = [] { return WORK::ACTS::GET::busy(::front()); },
      .ends = true});

}  // namespace
