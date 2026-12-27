// SPDX-License-Identifier: AGPL-3.0-or-later
#include "raised.menu.hpp"

#include <string_view>

#include "raised.menu.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using MENU::FIRST, MENU::SECOND, MENU::state;

Map<String, Whole> answers;

auto again(std::string_view whose, const RAISED::Control &at) -> Flag {
  const RAISED::Control &by = state().hung.at.control;
  return !whose.empty() && whose == state().name &&
         std::string_view(by.page) == at.page &&
         std::string_view(by.id) == at.id;
}

void raised(
  STRING::Hot whose, Vector<MENU::Line> lines, Flag filed,
  const RAISED::Control &at, RAISED::Seat seat = RAISED::BESIDE) {
  RAISED::close();
  RAISED::hang(state().hung, at, seat);
  state().hung.north = 0.0f;
  MENU::fill(FIRST, whose, std::move(lines), filed);
  MENU::still();
  MENU::settle(FIRST);
}

}  // namespace

void PHOTO::VIEWS::MENU::raise(STRING::Hot menu, const RAISED::Control &at) {
  if (::again(menu, at)) return lower();
  Vector<Line> rows = lines(menu);
  lower();
  if (!rows.empty()) ::raised(menu, std::move(rows), true, at);
}

void PHOTO::VIEWS::MENU::raise(
  STRING::Hot whose, const Vector<Item> &items, const RAISED::Control &at,
  RAISED::Seat seat) {
  if (::again(whose, at)) return lower();
  Vector<Line> rows;
  for (const Item &item : items)
    rows.push_back(
      {.text = item.text,
       .key = item.key,
       .able = item.able,
       .ticked = item.ticked,
       .begins = item.begins});
  lower();
  ::answers.erase(whose);
  if (!rows.empty()) ::raised(whose, std::move(rows), false, at, seat);
}

auto PHOTO::VIEWS::MENU::taken(STRING::Hot whose) -> Whole {
  const auto answer = ::answers.extract(whose);
  return answer.empty() ? NONE : answer.mapped();
}

void PHOTO::VIEWS::MENU::answer(STRING::Hot whose, Whole row) {
  ::answers[whose] = row;
}

void PHOTO::VIEWS::MENU::lower() {
  clear(SECOND);
  clear(FIRST);
}

auto PHOTO::VIEWS::MENU::GET::standing() -> STRING::Hot {
  return state(FIRST).name;
}

auto PHOTO::VIEWS::MENU::GET::second() -> STRING::Hot {
  return state(SECOND).name;
}

auto PHOTO::VIEWS::MENU::GET::raiser() -> const RAISED::Control & {
  static const RAISED::Control NOWHERE;
  return stands(FIRST) ? state(FIRST).hung.at.control : NOWHERE;
}
