// SPDX-License-Identifier: AGPL-3.0-or-later
#include "liquify.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot KEY = "Liquify";
constexpr Whole LAST = 210;

auto front() -> Whole { return SESSION::DOCUMENTS::GET::front(); }

auto able() -> Flag { return ::front() != 0 && !STEPS::GET::standing(); }

void raised() { LIQUIFY::raise(::front()); }

auto struck() -> Flag {
  if (!::able()) return false;
  ::raised();
  return true;
}

const Flag filed =
  MENU::offer(
    MENU::Row{
      .menu = "filter",
      .id = "filter.liquify",
      .rank = ::LAST,
      .act = ::raised,
      .able = ::able,
      .key = ::KEY}) &&
  HEARING::offer(
    HEARING::Act{
      {.area = "Edit",
       .act = ::KEY,
       .chord = {.code = 'X', .control = true, .shift = true}},
      ::struck});

}  // namespace
