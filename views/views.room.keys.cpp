// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.foot.hpp"
#include "views.hearing.hpp"
#include "views.room.hpp"
#include "views.steps.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using HEARING::Act;

constexpr STRING::Hot NAME = "room", NOTE = "note.mode";
constexpr Whole LAST = STEPS::SELECTION + 10;

auto hidden() -> Flag {
  const ROOM::Kept &kept = ROOM::GET::kept();
  if (kept.mode != ROOM::NORMAL) return false;
  ROOM::hide(!kept.bare);
  return true;
}

auto turned() -> Flag {
  ROOM::turn(ROOM::GET::kept().mode + 1);
  if (ROOM::GET::kept().mode != ROOM::NORMAL) FOOT::note(FOOT::TOLD, ::NOTE);
  return true;
}

auto left() -> Flag {
  if (ROOM::GET::kept().mode == ROOM::NORMAL) return false;
  ROOM::turn(ROOM::NORMAL);
  return true;
}

const Flag filed =
  HEARING::offer(
    Act{
      {.area = "Panels",
       .act = "Hide panels",
       .chord = {.code = INPUT::KEYS::TAB}},
      ::hidden}) &&
  HEARING::offer(
    Act{
      {.area = "View", .act = "Screen mode", .chord = {.code = 'F'}},
      ::turned}) &&
  STEPS::offer({.name = ::NAME, .rank = ::LAST, .escape = ::left});

}  // namespace
