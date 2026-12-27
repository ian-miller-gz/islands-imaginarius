// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../../text.hpp"
#include "range.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using RANGE::trial;
using RANGE::Trial;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot SELECTING = "note.selecting", BARE = "note.unmatched";
constexpr Whole DRAWN = 950;

auto covered(const PICTURE::Picture &picture) -> PICTURE::Selection {
  const PICTURE::Selection &after = trial().after;
  return after && after->size == picture.size ? after : nullptr;
}

void lens(const Trial &now, Flag stands) {
  const LENS::Sight sight = LENS::GET::sight(now.document);
  const Flag ours = sight.cover == ::covered;
  const LENS::Kind kind = now.view == RANGE::MASK ? LENS::GREY : LENS::FILM;
  if (stands && !(ours && sight.kind == kind))
    LENS::show(now.document, {kind, ::covered});
  if (!stands && ours) LENS::show(now.document, now.before);
}

void shown(const Trial &now) {
  const Flag stands = now.shows && now.after;
  ::lens(now, stands && now.view != RANGE::LINES);
  if (!stands) return ANTS::hide(now.document, ANTS::HAND);
  SELECTION::cover(now.document);
  if (now.view == RANGE::LINES)
    ANTS::show(now.document, ANTS::HAND, now.after);
  else
    ANTS::hide(now.document, ANTS::HAND);
  if (now.bare) FOOT::say(FOOT::PULL, PHOTO::TEXT::get(::BARE));
}

void landed(const Trial &now) {
  if (now.bare) return FOOT::note(FOOT::TOLD, ::BARE);
  static_cast<void>(SELECTION::take(
    now.document, *now.after, TOOLS::SELECT::NEW, RANGE::TITLE));
}

void turned() {
  Trial &now = trial();
  if (now.document == 0) return;
  if (!DOCUMENTS::GET::stands(now.document))
    return static_cast<void>(RANGE::drop());
  if (!now.read && SELECTION::vacant(now.document))
    now.read = std::make_shared<const PICTURE::Picture>(
      DOCUMENTS::GET::picture(now.document));
  if (!now.read) return;
  const Flag owes = !now.after || !(now.made == now.asked);
  if (owes && !now.works && (now.shows || now.lands))
    now.works = WORK::ACTS::ask({now.document, ::SELECTING, RANGE::job(now)});
  ::shown(now);
  if (!now.lands || owes) return;
  ::landed(now);
  static_cast<void>(RANGE::drop());
}

const Flag filed =
  VIEWS::offer(
    Turn{
      .name = RANGE::NAME, .stage = TURN, .rank = ::DRAWN, .turn = ::turned}) &&
  STEPS::offer(
    STEPS::Step{
      .name = RANGE::NAME,
      .rank = STEPS::ACT,
      .escape = [] { return trial().lands && RANGE::drop(); },
      .stands = [] { return trial().lands; },
      .ends = true});

}  // namespace
