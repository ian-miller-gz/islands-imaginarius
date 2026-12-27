// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "growing.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using GROWING::act;
using GROWING::Act;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace SELECT = TOOLS::SELECT;

constexpr STRING::Hot ACT = "act.growing";
constexpr Whole DRAWN = 105;

void shown(const Act &now) {
  if (!now.made.own) return;
  SELECTION::cover(now.document);
  ANTS::show(now.document, ANTS::HAND, now.made.all);
}

void begun(Act &now) {
  if (now.begun || !SELECTION::vacant(now.document)) return;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(now.document);
  const PICTURE::Cover none{picture.size};
  now.begun = true;
  now.made.own = std::make_shared<const PICTURE::Cover>(none);
  now.made.all = now.join == SELECT::NEW || !picture.selection
                   ? now.made.own
                   : picture.selection;
}

void landed(const Act &now) {
  static_cast<void>(
    SELECTION::take(now.document, *now.made.own, now.join, ::ACT));
  if (SELECTION::GET::join() == SELECT::NEW) SELECTION::choose(SELECT::ADD);
  static_cast<void>(GROWING::drop());
}

void turned() {
  Act &now = act();
  if (now.document == 0) return;
  if (now.document != DOCUMENTS::GET::front())
    return static_cast<void>(GROWING::drop());
  ::begun(now);
  if (!now.begun) return;
  const Flag waits = !now.stroke.spots.empty();
  if (waits && !now.works) static_cast<void>(GROWING::ask());
  ::shown(now);
  if (now.closed && !now.works && now.stroke.spots.empty()) ::landed(now);
}

void closed(Whole document) {
  if (document == act().document) static_cast<void>(GROWING::drop());
}

const Flag filed =
  VIEWS::offer(
    Turn{
      .name = "growing", .stage = TURN, .rank = ::DRAWN, .turn = ::turned}) &&
  DOCUMENTS::offer({.name = "growing", .closed = ::closed});

}  // namespace
