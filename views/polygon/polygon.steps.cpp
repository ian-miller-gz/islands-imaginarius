// SPDX-License-Identifier: AGPL-3.0-or-later
#include "polygon.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

auto stands() -> Flag { return POLYGON::act().document != 0; }

auto entered() -> Flag {
  if (!::stands()) return false;
  POLYGON::close();
  return true;
}

constexpr KEYS::Row BACK = {
  .area = "Select",
  .act = "Remove corner",
  .chord = {.action = INPUT::KEYS::ERASE}};

const Flag filed =
  STEPS::offer(
    STEPS::Step{
      .name = POLYGON::NAME,
      .rank = STEPS::ACT,
      .escape = POLYGON::drop,
      .enter = ::entered,
      .stands = ::stands,
      .undo = POLYGON::back,
      .redo = POLYGON::again,
      .redoable = [] { return !POLYGON::act().spare.empty(); }}) &&
  HEARING::offer(HEARING::Act{::BACK, POLYGON::back});

}  // namespace
