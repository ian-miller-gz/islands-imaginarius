// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "dock.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCK = PHOTO::VIEWS::DOCK;
using GUI::Event;
using PHOTO::DOCK::Want;

constexpr Whole BARS = DOCK::GROUPS - 1;

struct Pull {
  Whole bar = NONE;
  Float from = 0.0f, by = 0.0f;
  Vector<Want> wants;
  DOCK::Stands stands;
};
Pull hand;

auto bar(Whole at) -> String { return std::format("dock.bar.{}", at); }

auto moves(Whole at) -> Flag {
  Flag over = false, under = false;
  for (Whole group = 0; group < DOCK::GROUPS; ++group) {
    const Flag open =
      DOCK::box(group).h > 0.0f && !DOCK::stands()[group].folded;
    (group <= at ? over : under) |= open;
  }
  return over && under && DOCK::box(at).h > 0.0f;
}

void begun(GUI::Handle page) {
  for (const Event &event : GUI::GET::events(page))
    for (Whole at = 0; at < BARS; ++at)
      if (event.kind == Event::PRESSED && event.id == ::bar(at))
        ::hand = {
          at, GUI::GET::position(page, ::bar(at).c_str()).y, 0.0f,
          DOCK::wants(), DOCK::stands()};
}

void followed(Float by) {
  if (by == ::hand.by) return;
  ::hand.by = by;
  const Float room = ROOM::GET::plan().column.h;
  const Vector<Want> after =
    PHOTO::DOCK::pulled(::hand.wants, room, ::hand.bar, by);
  for (Whole group = 0; group < DOCK::GROUPS; ++group)
    if (after[group].share > 0.0f)
      DOCK::stands()[group].share = after[group].share;
  DOCK::reckon();
}

auto stands() -> Flag { return ::hand.bar != NONE; }

auto dropped() -> Flag {
  if (!::stands()) return false;
  DOCK::stands() = ::hand.stands;
  ::hand = {};
  DOCK::reckon();
  return true;
}

const Flag filed = STEPS::offer(
  {.name = DOCK::PAGE,
   .rank = STEPS::PULL,
   .escape = ::dropped,
   .stands = ::stands});

}  // namespace

void PHOTO::VIEWS::DOCK::pull() {
  const GUI::Handle page = FACE::GET::page(HEADS);
  ::begun(page);
  if (!::stands()) return;
  const Float at = GUI::GET::position(page, ::bar(::hand.bar).c_str()).y;
  ::followed(at - ::hand.from);
  if (!GUI::GET::held(page)) ::hand = {};
}

void PHOTO::VIEWS::DOCK::bars(GUI::Handle page) {
  const ROOM::Box &column = ROOM::GET::plan().column;
  for (Whole at = 0; at < ::BARS; ++at) {
    const auto [x, y, w, h] = box(at);
    const String id = ::bar(at);
    GUI::set(page, id.c_str(), GUI::Visibility{::moves(at)});
    GUI::set(page, id.c_str(), GUI::Position{0.0f, y - column.y + h});
    GUI::set(page, id.c_str(), GUI::Extent{w, PHOTO::DOCK::BAR});
  }
}
