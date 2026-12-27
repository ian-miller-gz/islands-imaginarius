// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "views.number.hpp"

namespace {
using namespace PHOTO;

struct Cell {
  GUI::Handle page = GUI::NONE;
  String id, text;
  Flag open = false;
  Whole poll = 0;
};
Cell now;
Cell left;

struct Called {
  GUI::Handle page = GUI::NONE;
  Whole poll = 0;
};
Called called;

auto came(GUI::Handle page, STRING::Hot id) -> Flag {
  const Flag open = GUI::GET::seated(page) || GUI::GET::held(page);
  const Flag fresh = ::now.page != page || ::now.id != id;
  if (fresh && ::now.open) ::left = std::move(::now);
  ::now = {
    page, id, String(GUI::GET::text(page, id)), GUI::GET::seated(page),
    GUI::GET::polls()};
  return fresh && !open;
}

}  // namespace

auto PHOTO::VIEWS::NUMBER::walked(
  GUI::Handle page, STRING::Hot id, Integer standing, Flag ended) -> String {
  const String at(GUI::GET::editing(page));
  if (::now.poll + 1 < GUI::GET::polls()) ::now = {}, ::left = {};
  if (at == id && ::came(page, id) && !ended) type(page, id, standing);
  const Flag rests = !GUI::GET::seated(page) && !GUI::GET::held(page) &&
                     !GUI::GET::pressed(page);
  if (ended && at == id && rests) ::called = {page, GUI::GET::polls()};
  if (at != id && ::now.page == page && ::now.id == id) {
    if (::now.open && !ended && !at.empty()) ::left = ::now;
    ::now = {};
  }
  if (::left.page != page || ::left.id != id) return {};
  return std::exchange(::left, {}).text;
}

auto PHOTO::VIEWS::NUMBER::entered(GUI::Handle page) -> Flag {
  return ::called.page == page && ::called.poll == GUI::GET::polls();
}
