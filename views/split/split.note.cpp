// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.foot.hpp"
#include "../views.rim.hpp"
#include "split.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot TABS = "region.head", BODY = "region.body";
constexpr STRING::Hot PLATE = "region.note", LABEL = "region.said";
constexpr Float SIZE = 13.0f, PAD = 12.0f, DEEP = 24.0f, UP = 16.0f;

}  // namespace

void PHOTO::VIEWS::SPLIT::note(Whole region) {
  const GUI::Handle page = GET::page(region);
  const ROOM::Plan &plan = ROOM::GET::plan();
  GUI::set(page, ::TABS, GUI::Visibility{plan.headed});
  const Float rim = RIM::GET::deep(), head = plan.headed ? SPLIT::HEAD : 0.0f;
  GUI::set(page, ::BODY, GUI::Position{rim, head + rim});
  const String &said = FOOT::GET::note();
  const Flag stands = plan.foot.w <= 0.0f && !said.empty();
  GUI::set(page, ::PLATE, GUI::Visibility{stands});
  if (!stands) return;
  const ROOM::Box room = box(region);
  const Float wide = ROOM::wide(said, ::SIZE) + 2 * ::PAD;
  GUI::set(
    page, ::PLATE, GUI::Position{(room.w - wide) / 2, room.h - ::UP - ::DEEP});
  GUI::set(page, ::PLATE, GUI::Extent{wide, ::DEEP});
  GUI::set(page, ::LABEL, GUI::Text{said});
}
