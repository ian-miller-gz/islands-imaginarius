// SPDX-License-Identifier: AGPL-3.0-or-later
#include "history.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr Whole RANK = 120;

void turned() {
  if (!DOCK::GET::shown(PAST::NAME)) return;
  const GUI::Handle page = FACE::GET::page(PAST::NAME);
  if (page == GUI::NONE) return;
  const Whole front = SESSION::DOCUMENTS::GET::front();
  PAST::press(page, front);
  PAST::rows(page, front);
}

const Flag filed =
  VIEWS::offer(
    Turn{
      .name = PAST::NAME, .stage = TURN, .rank = ::RANK, .turn = ::turned}) &&
  FACE::offer(
    FACE::Page{
      .name = PAST::NAME,
      .layout = PAST::NAME,
      .rank = FACE::PANEL,
      .panel = "history.panel",
      .seat = DOCK::GET::seat}) &&
  DOCK::offer(
    DOCK::Panel{
      .name = PAST::NAME,
      .page = PAST::NAME,
      .title = "dock.history",
      .group = DOCK::PROPERTIES,
      .rank = 3});

}  // namespace
