// SPDX-License-Identifier: AGPL-3.0-or-later
#include <island/graphics/text/text.hpp>
#include <island/gui/nga.hpp>

#include "../../views.hpp"
#include "canvas.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using GUI::NGA::Wheel;

Flag plain = false;

void zoomed(Whole region, const Wheel &turn) {
  const Float scale = VIEWPORTS::GET::standing(region).scale;
  VIEWPORTS::zoom(
    region, {turn.across, turn.down}, VIEWPORT::turned(scale, turn.turns));
}

void scrolled(Whole region, const Wheel &turn) {
  const Float scale = VIEWPORTS::GET::standing(region).scale;
  const Float by =
    -turn.turns * VIEWPORT::NOTCH * GFX::TEXT::GET::scale() / scale;
  VIEWPORTS::pan(
    region, turn.shift ? VIEWPORT::Point{by, 0.0f} : VIEWPORT::Point{0.0f, by});
}

}  // namespace

void PHOTO::VIEWS::CANVAS::zooming(Flag plain) { ::plain = plain; }

auto PHOTO::VIEWS::CANVAS::GET::zooming() -> Flag { return ::plain; }

void PHOTO::VIEWS::CANVAS::wheel(Whole region) {
  const Wheel turn =
    GUI::NGA::GET::wheel(SPLIT::GET::page(region), PRESS::BOARD);
  if (turn.turns == 0.0f || carried() || SPLIT::GET::under() == NONE) return;
  if (REGIONS::GET::document(region) == 0) return;
  const Flag other = turn.control || INPUT::GET::pointer().alt;
  const Flag zooms = other ? !::plain : ::plain && !turn.shift;
  zooms ? ::zoomed(region, turn) : ::scrolled(region, turn);
}
