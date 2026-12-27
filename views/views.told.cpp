// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../cartridge.hpp"
#include "views.face.hpp"
#include "views.frame.hpp"
#include "views.room.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot PAGE = "told";
constexpr STRING::Hot PLATE = "told.plate", LABEL = "told.label";
constexpr STRING::Hot TIP = "tip", LINE = "tip.label";
constexpr Whole LAST = 1000;
constexpr Float AIR = 4.0f;
constexpr Float ROWS = 3.0f;

Flag stands = false;

auto topmost(GUI::Handle page, const String &id) -> String {
  const auto dot = id.rfind('.');
  if (dot == String::npos) return id;
  const String first = id.substr(0, dot) + ".0",
               next = id.substr(0, dot) + ".1";
  if (GUI::GET::measured(page, first.c_str()).h <= 0) return id;
  const Float top = GUI::GET::origin(page, first.c_str()).y;
  const Float down = GUI::GET::origin(page, id.c_str()).y - top;
  const Float high = GUI::GET::measured(page, id.c_str()).h;
  const Flag grid = GUI::GET::origin(page, next.c_str()).y == top;
  return grid && down < ::ROWS * high ? first : id;
}

auto clear(GUI::Handle page, const GUI::Extent &size) -> GUI::Position {
  GUI::Position at = GUI::GET::position(page, ::TIP);
  const String id = String(GUI::GET::hover(page));
  if (id.empty()) return at;
  const String top = ::topmost(page, id);
  const GUI::Position from = GUI::GET::origin(page, top.c_str());
  const GUI::Extent whole = GUI::GET::measured(page, id.c_str());
  const Flag covers =
    top != id || (at.y < from.y + whole.h && at.y + size.h > from.y);
  const Float above = from.y - size.h - ::AIR;
  if (covers) at.y = above < 0 ? from.y + whole.h + ::AIR : above;
  return at;
}

void turned() {
  const GUI::Handle over = FACE::GET::over();
  ::stands = over != GUI::NONE && GUI::GET::visibility(over, ::TIP);
  if (!::stands) return;
  const GUI::Handle page = FACE::GET::page(::PAGE);
  const GUI::Extent size = GUI::GET::extent(over, ::TIP);
  GUI::set(page, ::PLATE, ::clear(over, size));
  GUI::set(page, ::PLATE, size);
  GUI::set(page, ::LABEL, GUI::Text{String(GUI::GET::text(over, ::LINE))});
}

auto placed() -> GFX::Viewport {
  return ::stands ? ROOM::placed(ROOM::GET::window()) : GFX::Viewport{};
}

const Flag filed =
  VIEWS::offer(
    Turn{.name = ::PAGE, .stage = TURN, .rank = ::LAST, .turn = ::turned}) &&
  FACE::offer(
    FACE::Page{
      .name = ::PAGE, .layout = ::PAGE, .rank = FACE::TOLD, .place = ::placed});

}  // namespace
