// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../views.rim.hpp"
#include "rulers.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PHOTO::RULER::DEEP;

constexpr Whole SEATED = 940;

void roomed() {
  Flag any = false;
  for (Whole region = 0; region < SPLIT::REGIONS; ++region)
    any = any || PRESS::GET::shown(region);
  RIM::set(any && RULERS::GET::shown() ? DEEP : 0.0f);
}

void seat(GUI::Handle page, STRING::Hot id, const ROOM::Box &box) {
  GUI::set(page, id, GUI::Visibility{box.w > 0.0f && box.h > 0.0f});
  GUI::set(page, id, GUI::Position{box.x, box.y});
  GUI::set(page, id, GUI::Extent{box.w, box.h});
}

void seated() {
  const Flag shown = RULERS::GET::shown();
  const Float head = ROOM::GET::plan().headed ? SPLIT::HEAD : 0.0f;
  for (Whole region = 0; region < SPLIT::REGIONS; ++region) {
    const GUI::Handle page = SPLIT::GET::page(region);
    if (page == GUI::NONE) continue;
    const Flag stands = shown && PRESS::GET::shown(region);
    const ROOM::Box body =
      stands ? ROOM::boxed(SPLIT::GET::body(region)) : ROOM::Box{};
    ::seat(page, RULERS::NORTH, {DEEP, head, body.w, stands ? DEEP : 0.0f});
    ::seat(
      page, RULERS::WEST, {0.0f, head + DEEP, stands ? DEEP : 0.0f, body.h});
  }
}

const Flag filed =
  VIEWS::offer(Turn{.name = "rulers", .stage = HEAD, .turn = ::roomed}) &&
  VIEWS::offer(
    Turn{
      .name = "rulers", .stage = TURN, .rank = ::SEATED, .turn = ::seated});

}  // namespace
