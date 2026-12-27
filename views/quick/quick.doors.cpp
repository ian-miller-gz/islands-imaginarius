// SPDX-License-Identifier: AGPL-3.0-or-later
#include "quick.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole RANK = 320;

auto front() -> Whole { return DOCUMENTS::GET::front(); }

auto able() -> Flag { return ::front() != 0 && !STEPS::GET::standing(); }

void turned() { QUICK::turn(::front()); }

auto struck() -> Flag {
  if (::front() != 0) ::turned();
  return ::front() != 0;
}

const Flag filed =
  MENU::offer(
    MENU::Row{
      .menu = "select",
      .id = "select.quick",
      .rank = ::RANK,
      .act = ::turned,
      .able = ::able,
      .ticked = [] { return QUICK::GET::standing(::front()); },
      .key = QUICK::KEY}) &&
  HEARING::offer(
    HEARING::Act{
      {.area = "Select", .act = QUICK::KEY, .chord = {.code = 'Q'}},
      ::struck,
      true});

}  // namespace
