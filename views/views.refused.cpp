// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.refused.hpp"

#include <algorithm>
#include <cmath>

#include <island/input.hpp>

#include "../text.hpp"
#include "views.face.hpp"
#include "views.foot.hpp"
#include "views.frame.hpp"
#include "views.refused.internal.hpp"
#include "views.room.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using MENU::Row;

constexpr STRING::Hot PAGE = "refused", PLATE = "refused.plate";
constexpr STRING::Hot LABEL = "refused.label", ACT = "refused.act";
constexpr Whole LAST = 1001;
constexpr Float LETTERS = 14.0f, DEEP = 28.0f, WEST = 12.0f, AWAY = 16.0f;

struct Standing {
  String text;
  const Row *row = nullptr;
  ROOM::Box at;
};
Standing standing;

auto named(const Row *row) -> Float {
  if (row == nullptr) return 0.0f;
  return ROOM::wide(PHOTO::TEXT::get(row->id), ::LETTERS) + 2 * ::WEST;
}

auto placed(Float wide) -> ROOM::Box {
  const INPUT::Pointer &pointer = INPUT::GET::pointer();
  const ROOM::Box at = ROOM::boxed({pointer.x, pointer.y, 0.0f, 0.0f});
  const ROOM::Box window = ROOM::GET::window();
  const Float top = ROOM::GET::top();
  const Float below = at.y + ::AWAY + ::DEEP;
  return {
    std::max(ROOM::AIR, std::min(at.x + ::AWAY, window.w - wide - ROOM::AIR)),
    below + ROOM::AIR <= window.h ? std::max(at.y + ::AWAY, top)
                                  : at.y - ::AWAY - ::DEEP,
    wide, ::DEEP};
}

void written(GUI::Handle page) {
  const auto &[text, row, at] = ::standing;
  const Float act = ::named(row);
  GUI::set(page, ::PLATE, GUI::Position{at.x, at.y});
  GUI::set(page, ::PLATE, GUI::Extent{at.w, at.h});
  GUI::set(page, ::LABEL, GUI::Extent{at.w - 2 * ::WEST - act, ::LETTERS + 2});
  GUI::set(page, ::LABEL, GUI::Text{text});
  GUI::set(page, ::ACT, GUI::Visibility{row != nullptr});
  if (row == nullptr) return;
  GUI::set(page, ::ACT, GUI::Text{PHOTO::TEXT::get(row->id)});
  GUI::set(page, ::ACT, GUI::Position{at.w - act - 2.0f, 2.0f});
  GUI::set(page, ::ACT, GUI::Extent{act, ::DEEP - 4.0f});
}

void turned() {
  if (::standing.text.empty()) return;
  const GUI::Handle page = FACE::GET::page(::PAGE);
  const Row *row = ::standing.row;
  const Flag pressed = row != nullptr && GUI::GET::clicked(page, ::ACT);
  const Flag told = FOOT::GET::note() == ::standing.text;
  if (pressed || (!told && FACE::GET::over() != page)) ::standing = {};
  if (pressed) return row->act();
  ::written(page);
}

auto seated() -> GFX::Viewport {
  if (::standing.text.empty()) return {};
  return ROOM::placed(ROOM::GET::window());
}

const Flag filed =
  VIEWS::offer(
    Turn{.name = ::PAGE, .stage = TURN, .rank = ::LAST, .turn = ::turned}) &&
  FACE::offer(
    FACE::Page{
      .name = ::PAGE,
      .layout = ::PAGE,
      .rank = FACE::TOLD - 1,
      .place = ::seated});

}  // namespace

void PHOTO::VIEWS::REFUSED::raise(const String &id, const String &text) {
  const Row *row = help(id);
  const Float wide = ROOM::wide(text, ::LETTERS) + 2 * ::WEST;
  const Float act = row == nullptr ? 0.0f : ::named(row) + 2.0f;
  ::standing = {text, row, ::placed(std::ceil(wide + act))};
}
