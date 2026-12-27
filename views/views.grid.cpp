// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.grid.hpp"

#include "../viewport.hpp"
#include "views.rulers.hpp"
#include "views.viewports.hpp"

using namespace PHOTO;

auto PHOTO::VIEWS::GRID::GET::drawn(Whole region) -> Shown {
  if (!RULERS::GET::extras()) return {false, false};
  const Float scale = VIEWPORTS::GET::standing(region).scale;
  const Whole pace = RULERS::GET::spacing();
  return {
    VIEWPORT::GRID::pixels(scale),
    RULERS::GET::grid() && VIEWPORT::GRID::cells({pace, pace, 0, 0}, scale)};
}
