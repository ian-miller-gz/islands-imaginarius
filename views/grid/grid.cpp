// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../views.hpp"
#include "../views.rulers.hpp"
#include "../views.snap.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot AREA = "View", MENU_OF = "view", ACT = "Grid";

auto able() -> Flag { return PRESS::GET::shown(SPLIT::GET::focus()); }

auto seen() -> Flag { return RULERS::GET::grid() && RULERS::GET::extras(); }

auto turned() -> Flag {
  RULERS::grid(!::seen());
  return true;
}

void snapped() { SNAP::show(!SNAP::GET::shown()); }

const Flag filed =
  HEARING::offer(
    HEARING::Act{
      {.area = ::AREA,
       .act = ::ACT,
       .chord = {.code = '\'', .control = true},
       .view = PRESS::VIEW},
      ::turned}) &&
  MENU::offer(
    {.menu = ::MENU_OF,
     .id = "view.grid",
     .rank = 130,
     .act = [] { static_cast<void>(::turned()); },
     .able = ::able,
     .ticked = ::seen,
     .key = ::ACT}) &&
  MENU::offer(
    {.menu = ::MENU_OF,
     .id = "view.snap",
     .rank = 150,
     .act = ::snapped,
     .able = ::able,
     .ticked = SNAP::GET::shown});

}  // namespace
