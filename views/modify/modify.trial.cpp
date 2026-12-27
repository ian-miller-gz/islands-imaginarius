// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../session.hpp"
#include "../../text.hpp"
#include "modify.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using MODIFY::trial;
using MODIFY::Trial;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot SELECTING = "note.selecting";
constexpr STRING::Hot EMPTIED = "note.emptied", NAME = "modify";
constexpr Whole DRAWN = 950;

void landed(const Trial &last) {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(last.document);
  if (last.bare) return FOOT::note(FOOT::TOLD, ::EMPTIED);
  PICTURE::Picture after = picture;
  after.selection = last.after;
  static_cast<void>(DOCUMENTS::apply(
    last.document,
    PICTURE::edit(PICTURE::SELECTED, picture, std::move(after), last.name)));
}

void outlined(const Trial &now) {
  if (!now.shows || !now.after) return ANTS::hide(now.document, ANTS::HAND);
  SELECTION::cover(now.document);
  ANTS::show(now.document, ANTS::HAND, now.after);
  if (now.bare) FOOT::say(FOOT::PULL, PHOTO::TEXT::get(::EMPTIED));
}

void turned() {
  Trial &now = trial();
  if (now.document == 0) return;
  if (!DOCUMENTS::GET::stands(now.document))
    return static_cast<void>(MODIFY::drop());
  if (!now.before && SELECTION::vacant(now.document))
    now.before = DOCUMENTS::GET::picture(now.document).selection;
  if (!now.before) return;
  const Flag owes = !now.after || now.made != now.asked;
  if (owes && !now.works && (now.shows || now.lands))
    now.works = WORK::ACTS::ask({now.document, ::SELECTING, MODIFY::job(now)});
  ::outlined(now);
  if (!now.lands || owes) return;
  ::landed(now);
  static_cast<void>(MODIFY::drop());
}

const Flag filed =
  VIEWS::offer(
    Turn{.name = ::NAME, .stage = TURN, .rank = ::DRAWN, .turn = ::turned}) &&
  STEPS::offer(
    STEPS::Step{
      .name = ::NAME,
      .rank = STEPS::ACT,
      .escape = [] { return trial().lands && MODIFY::drop(); },
      .stands = [] { return trial().lands; },
      .ends = true});

}  // namespace
