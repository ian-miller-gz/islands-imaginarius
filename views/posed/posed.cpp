// SPDX-License-Identifier: AGPL-3.0-or-later
#include "posed.hpp"

#include <utility>

#include "../../disk.hpp"
#include "../../session.hpp"
#include "../../work.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using POSED::state;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace POSE = TOOLS::POSE;

constexpr STRING::Hot NOTHING = "note.unselected";

auto barred(const PICTURE::Picture &picture, const POSE::Wish &wish)
  -> PICTURE::Bar {
  PICTURE::Bar bar = POSE::barred(picture, wish, true);
  if (bar.layer != NONE || POSE::taking(picture, wish) != POSE::LAYERS)
    return bar;
  bar = PICTURE::barred(picture, picture.aimed);
  if (!bar.hidden) return {};
  bar.locked = bar.made = false;
  return bar;
}

void asked() {
  ++state().asked;
  state().changed = DISK::GET::clock();
}

}  // namespace

auto PHOTO::VIEWS::POSED::state() -> Standing & {
  static Standing one;
  return one;
}

auto PHOTO::VIEWS::POSED::lying() -> POSE::Lie {
  const Standing &now = state();
  return now.bent ? now.lie : POSE::moved(*now.held, now.by);
}

auto PHOTO::VIEWS::POSED::open(
  Whole document, STRING::Hot whose, const POSE::Wish &wish) -> Answer {
  if (!DOCUMENTS::GET::stands(document)) return REFUSED;
  yield(true);
  if (GET::standing() || !PIECE::GET::idle(document)) return WAIT;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  if (POSE::taking(picture, wish) == POSE::OUTLINE && !picture.selection) {
    FOOT::note(FOOT::TOLD, ::NOTHING);
    return REFUSED;
  }
  if (const PICTURE::Bar bar = ::barred(picture, wish); bar.layer != NONE) {
    DOCUMENTS::refuse(document, bar);
    return REFUSED;
  }
  state() = {.document = document, .whose = whose, .wish = wish};
  state().taking = POSE::taking(picture, wish);
  state().before = picture;
  static_cast<void>(SURFACE::show(document, NAME, picture));
  if (take()) return OPEN;
  static_cast<void>(drop());
  return REFUSED;
}

void PHOTO::VIEWS::POSED::show(const POSE::Lie &lie) {
  Standing &now = state();
  if (now.document == 0 || now.landing) return;
  if (lie.by) return show(*lie.by);
  now.bent = true;
  now.lie = lie;
  ::asked();
}

void PHOTO::VIEWS::POSED::show(PICTURE::Cell by) {
  Standing &now = state();
  if (now.document == 0 || now.landing || (!now.bent && now.by == by)) return;
  now.bent = false;
  now.by = by;
  ::asked();
}

auto PHOTO::VIEWS::POSED::drop() -> Flag {
  const Standing last = std::exchange(state(), {});
  if (last.document == 0) return false;
  SURFACE::back(last.document, NAME);
  if (last.lined != 0) ANTS::hide(last.document, ANTS::HAND);
  if (last.work) static_cast<void>(WORK::ACTS::halt(last.document));
  return !last.landed;
}
