// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>
#include <string_view>

#include "../../text.hpp"
#include "../../tools.hpp"
#include "strip.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace SLOTS = PHOTO::TOOLS::SLOTS;

const String ONWARD = "Shift+";
constexpr STRING::Hot MENU_PAGE = "menu", ROWS = "menu.rows";

Whole raised = NONE;

auto items(const Vector<Whole> &members, Whole now) -> Vector<MENU::Item> {
  Vector<MENU::Item> items;
  for (const Whole member : members) {
    const ROSTER::Tool &tool = ROSTER::GET::tools()[member];
    const String key = HEARING::spelled(tool.key);
    items.push_back(
      {.text = PHOTO::TEXT::get(String("tool.") + tool.name),
       .key = member == now ? key : ::ONWARD + key,
       .ticked = member == ROSTER::GET::place()});
  }
  return items;
}

}  // namespace

void PHOTO::VIEWS::STRIP::GROUP::raise(Whole slot) {
  const Vector<SLOTS::Seat> seats = ROSTER::GET::seats();
  const Vector<Whole> members = SLOTS::members(seats, slot);
  const Whole now = SLOTS::shown(seats, ROSTER::GET::place(), slot);
  if (members.size() < 2) return;
  const String button = STRIP::button(slot);
  ::raised = slot;
  MENU::raise(
    STRIP::PAGE, ::items(members, now), {STRIP::PAGE, button.c_str()},
    RAISED::ASIDE);
}

auto PHOTO::VIEWS::STRIP::GROUP::stands() -> Flag {
  return std::string_view(MENU::GET::standing()) == STRIP::PAGE;
}

void PHOTO::VIEWS::STRIP::GROUP::choose(Whole item) {
  const Vector<Whole> members = SLOTS::members(ROSTER::GET::seats(), ::raised);
  if (item < members.size())
    ROSTER::take(ROSTER::GET::tools()[members[item]].name);
}

auto PHOTO::VIEWS::STRIP::GROUP::row(GUI::Position at) -> Whole {
  const GUI::Handle menu = FACE::GET::page(::MENU_PAGE);
  const Whole shown = GUI::GET::window(menu, ::ROWS);
  for (Whole row = 0; row < shown; ++row) {
    const String id = std::format("{}.{}", ::ROWS, row);
    const auto [x, y] = GUI::GET::origin(menu, id.c_str());
    const auto [w, h] = GUI::GET::measured(menu, id.c_str());
    if (at.x >= x && at.x < x + w && at.y >= y && at.y < y + h) return row;
  }
  return NONE;
}
