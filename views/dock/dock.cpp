// SPDX-License-Identifier: AGPL-3.0-or-later
#include "dock.internal.hpp"

#include <string_view>

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCK = PHOTO::VIEWS::DOCK;

constexpr Whole AFTER_ROOM = 1, HANDS = 10, PANELS = 15, LAST = 910;

auto placed() -> GFX::Viewport {
  return ROOM::placed(ROOM::GET::plan().column);
}

void handled() {
  DOCK::press();
  DOCK::pull();
  DOCK::scroll();
}

void turned() {
  for (Whole group = 0; group < DOCK::GROUPS; ++group)
    if (const DOCK::Panel *one = DOCK::front(group);
        one != nullptr && one->turn != nullptr && DOCK::GET::shown(one->name))
      one->turn(DOCK::GET::room(one->name));
}

void written() {
  DOCK::reckon();
  const GUI::Handle page = FACE::GET::page(DOCK::HEADS);
  if (page == GUI::NONE) return;
  DOCK::seat();
  DOCK::heads(page);
  DOCK::bars(page);
  DOCK::thumbs(page);
}

auto taken(Stage stage, Whole rank, void (*turn)()) -> Turn {
  return {.name = DOCK::PAGE, .stage = stage, .rank = rank, .turn = turn};
}

const Flag filed = VIEWS::offer(::taken(HEAD, ::AFTER_ROOM, DOCK::reckon)) &&
                   VIEWS::offer(::taken(TURN, ::HANDS, ::handled)) &&
                   VIEWS::offer(::taken(TURN, ::PANELS, ::turned)) &&
                   VIEWS::offer(::taken(TURN, ::LAST, ::written)) &&
                   FACE::offer(
                     FACE::Page{
                       .name = DOCK::PAGE,
                       .layout = DOCK::PAGE,
                       .rank = FACE::DOCK,
                       .place = ::placed,
                       .panel = "dock.ground"}) &&
                   FACE::offer(
                     FACE::Page{
                       .name = DOCK::HEADS,
                       .layout = DOCK::HEADS,
                       .rank = FACE::PANEL + 1,
                       .place = ::placed});

}  // namespace

auto PHOTO::VIEWS::DOCK::GET::shown(STRING::Hot name) -> Flag {
  return room(name).h > 0.0f;
}

auto PHOTO::VIEWS::DOCK::GET::room(STRING::Hot name) -> ROOM::Box {
  const Panel *one = panel(name);
  if (one == nullptr) return {};
  const Panel *before = front(one->group);
  if (std::string_view(before->name) != name) return {};
  const auto [x, y, w, h] = box(one->group);
  if (h <= PHOTO::DOCK::HEAD) return {};
  return {x, y + PHOTO::DOCK::HEAD, w, h - PHOTO::DOCK::HEAD};
}

auto PHOTO::VIEWS::DOCK::GET::seat(STRING::Hot page) -> GFX::Viewport {
  for (const Panel &one : panels())
    if (std::string_view(one.page) == page)
      return ROOM::placed(room(one.name));
  return {};
}
