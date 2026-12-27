// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.zoom.hpp"

#include <algorithm>

#include <island/input.hpp>

#include "../cartridge.hpp"
#include "split/split.hpp"
#include "views.face.hpp"
#include "views.press.hpp"
#include "views.regions.hpp"
#include "views.surface.hpp"
#include "views.viewports.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr Float HALF = 0.5f;
constexpr Char SPACE = ' ';

auto region() -> Whole {
  const Whole one = SPLIT::GET::focus();
  const INPUT::Pointer &pointer = INPUT::GET::pointer();
  const Flag carried = pointer.middle || pointer.right;
  return PRESS::GET::shown(one) && !carried ? one : NONE;
}

void zoomed(Whole region, Float scale) {
  const PRESS::GET::Hover hover = PRESS::GET::hovered();
  if (hover.over && hover.region == region)
    VIEWPORTS::zoom(region, hover.at, scale);
  else
    VIEWPORTS::zoom(region, scale);
}

}  // namespace

auto PHOTO::VIEWS::ZOOM::step(Integer turns) -> Flag {
  const Whole one = ::region();
  if (one == NONE) return false;
  const Float scale = VIEWPORTS::GET::standing(one).scale;
  ::zoomed(one, VIEWPORT::stepped(scale, turns));
  return true;
}

auto PHOTO::VIEWS::ZOOM::to(Float scale) -> Flag {
  const Whole one = ::region();
  if (one != NONE) ::zoomed(one, scale);
  return one != NONE;
}

auto PHOTO::VIEWS::ZOOM::fit() -> Flag {
  const Whole one = ::region();
  if (one != NONE) VIEWPORTS::stand(one, {.grown = true});
  return one != NONE;
}

auto PHOTO::VIEWS::ZOOM::fill() -> Flag {
  const Whole one = ::region();
  if (one == NONE) return false;
  const Whole document = REGIONS::GET::document(one);
  const PICTURE::Size size = SURFACE::GET::shown(document).size;
  VIEWPORTS::stand(
    one, {VIEWPORT::fill(size, VIEWPORTS::GET::screen(one)),
          {Float(size.w) * ::HALF, Float(size.h) * ::HALF},
          false});
  return true;
}

auto PHOTO::VIEWS::ZOOM::GET::able() -> Flag {
  return PRESS::GET::shown(SPLIT::GET::focus());
}

auto PHOTO::VIEWS::ZOOM::GET::spaced() -> Flag {
  return INPUT::GET::held(Whole(::SPACE)) &&
         std::ranges::none_of(FACE::GET::pages(), [](const FACE::Page &page) {
           return GUI::GET::seated(FACE::GET::page(page.name));
         });
}
