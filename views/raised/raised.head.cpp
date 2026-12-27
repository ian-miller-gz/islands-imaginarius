// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "raised.canvas.hpp"
#include "raised.internal.hpp"

namespace {
using namespace PHOTO::VIEWS;
using RAISED::Level;

constexpr STRING::Hot GROUND = "raised.plate", GRIP = "raised.head",
                      TITLE = "raised.title";

constexpr Float MARK = 26.0f, RIM = 3.0f;

template <Level LEVEL>
auto placed() -> GFX::Viewport {
  return RAISED::window(LEVEL) == nullptr
           ? GFX::Viewport{}
           : ROOM::placed(RAISED::state(LEVEL).hung.box);
}

template <Level LEVEL>
auto offered(Whole rank) -> Flag {
  return FACE::offer(
    FACE::Page{
      .name = RAISED::PLATES[LEVEL],
      .layout = RAISED::PLATE,
      .rank = rank - 1,
      .place = ::placed<LEVEL>,
      .panel = ::GROUND});
}

const Flag filed = ::offered<RAISED::UNDER>(FACE::HELD) &&
                   ::offered<RAISED::OVER>(FACE::RAISED);

void seated(Level level) {
  const RAISED::Window *stands = RAISED::window(level);
  if (stands == nullptr) return;
  RAISED::Standing &now = RAISED::state(level);
  const GUI::Extent size = GUI::GET::extent(RAISED::page(level), stands->panel);
  const Float wide = std::round(size.w), deep = std::round(size.h);
  RAISED::Hung &hung = now.hung;
  if (now.pulled)
    hung.box =
      RAISED::within({hung.box.x, hung.box.y, wide, deep}, RAISED::room());
  else
    RAISED::hang(hung, wide, deep);
  const GUI::Handle plate = FACE::GET::page(RAISED::PLATES[level]);
  GUI::set(plate, ::GRIP, GUI::Position{hung.box.x, hung.box.y});
  GUI::set(plate, ::GRIP, GUI::Extent{hung.box.w, RAISED::HEAD});
  GUI::set(plate, ::TITLE, GUI::Text{now.title});
  GUI::set(
    plate, RAISED::CLOSE,
    GUI::Position{hung.box.x + hung.box.w - ::MARK, hung.box.y + ::RIM});
}

}  // namespace

void PHOTO::VIEWS::RAISED::settle() {
  ::seated(UNDER);
  ::seated(OVER);
}

void PHOTO::VIEWS::RAISED::pull(Level level) {
  if (window(level) == nullptr) return;
  Standing &now = state(level);
  const auto at = GUI::GET::position(FACE::GET::page(PLATES[level]), ::GRIP);
  if (at.x == now.hung.box.x && at.y == now.hung.box.y) return;
  now.pulled = true;
  now.hung.box.x = std::round(at.x);
  now.hung.box.y = std::round(at.y);
  if (now.hung.seat == CANVAS) carry(now.hung.box);
}

auto PHOTO::VIEWS::RAISED::room() -> ROOM::Box {
  const ROOM::Box whole = ROOM::GET::window();
  const Float top = ROOM::GET::under();
  return {0.0f, top, whole.w, std::max(whole.h - top, 0.0f)};
}
