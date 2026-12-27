// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "../../views.hpp"
#include "form.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using ROOM::Box;

auto holds(const Box &box, GUI::Position at) -> Flag {
  return at.x >= box.x && at.y >= box.y && at.x < box.x + box.w &&
         at.y < box.y + box.h;
}

auto pictured(GUI::Position at) -> Flag {
  for (Whole region = 0; region < SPLIT::REGIONS; ++region)
    if (
      PRESS::GET::shown(region) &&
      REGIONS::GET::document(region) == FORM::state().document &&
      ::holds(ROOM::boxed(SPLIT::GET::body(region)), at))
      return true;
  return false;
}

auto zoomed(GUI::Position at) -> Flag {
  const GUI::Handle page = FACE::GET::page("photo");
  const auto [x, y] = GUI::GET::origin(page, "foot.zoom");
  const auto [w, h] = GUI::GET::measured(page, "foot.zoom");
  return ::holds({x, y, w, h}, at);
}

const Flag filed = PRESS::offer(
  {.name = FORM::NAME, .rank = PRESS::HAND, .asked = [](const PRESS::Pull &) {
     return RAISED::GET::stands(FORM::NAME);
   }});

}  // namespace

auto PHOTO::VIEWS::FORM::reaches(GUI::Position at) -> Flag {
  if (at.y >= ROOM::GET::under()) return ::pictured(at) || ::zoomed(at);
  const ROOM::Plan &plan = ROOM::GET::plan();
  return !::holds(plan.words, at) && !::holds(plan.find, at) &&
         !::holds(plan.doors, at);
}
