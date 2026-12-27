// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../tools.hpp"
#include "../viewport.hpp"

namespace PHOTO::VIEWS::SNAP {

void show(Flag on);

enum Ways { BOTH, ACROSS, DOWN };

auto ways(TOOLS::HANDLES::Part part) -> Ways;

auto moved(
  Whole region, const PICTURE::Window &box, VIEWPORT::Point by,
  const Vector<Whole> &besides = {}, Ways ways = BOTH) -> VIEWPORT::Point;

auto at(
  Whole region, VIEWPORT::Point place, const Vector<Whole> &besides = {},
  Ways ways = BOTH) -> VIEWPORT::Point;

auto cell(Whole region, VIEWPORT::Point place, VIEWPORT::Point other)
  -> PICTURE::Cell;

auto guided(Whole region, VIEWPORT::Point place, Flag upright)
  -> VIEWPORT::Point;

namespace GET {

auto shown() -> Flag;

}  // namespace GET

}  // namespace PHOTO::VIEWS::SNAP
