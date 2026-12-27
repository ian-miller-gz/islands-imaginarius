// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/graphics/text/text.hpp>

#include "../session.hpp"
#include "views.grid.hpp"
#include "views.press.hpp"
#include "views.rulers.hpp"
#include "views.snap.lines.hpp"
#include "views.viewports.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace VALUES = SESSION::VALUES;

constexpr Float REACH = 6.0f;

Flag on = true;

const Flag filed =
  VALUES::offer(VALUES::flagged<SNAP::GET::shown, SNAP::show>("snap", true));

}  // namespace

void PHOTO::VIEWS::SNAP::show(Flag on) { ::on = on; }

auto PHOTO::VIEWS::SNAP::GET::shown() -> Flag { return ::on; }

auto PHOTO::VIEWS::SNAP::reach(Whole region) -> Float {
  if (!::on || PRESS::GET::fed()) return 0.0f;
  return ::REACH * GFX::TEXT::GET::scale() /
         VIEWPORTS::GET::standing(region).scale;
}

auto PHOTO::VIEWS::SNAP::pace(Whole region) -> Float {
  return GRID::GET::drawn(region).cells ? Float(RULERS::GET::spacing()) : 0.0f;
}

auto PHOTO::VIEWS::SNAP::ways(TOOLS::HANDLES::Part part) -> Ways {
  namespace HANDS = TOOLS::HANDLES;
  if (part == HANDS::NORTH || part == HANDS::SOUTH) return DOWN;
  if (part == HANDS::EAST || part == HANDS::WEST) return ACROSS;
  return BOTH;
}
