// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "views.press.hpp"
#include "views.regions.hpp"
#include "views.viewports.internal.hpp"

namespace {

using namespace PHOTO;
using namespace PHOTO::VIEWS;
using VIEWPORT::Stand;

constexpr Float HALF = 0.5f, AIR = 8.0f;

auto loose(Whole region, VIEWPORT::Size old, Flag grown) -> Stand {
  return {
    VIEWPORT::fit(old, VIEWPORTS::GET::aired(region), grown),
    {Float(old.w) * ::HALF, Float(old.h) * ::HALF},
    false};
}

}  // namespace

void PHOTO::VIEWS::VIEWPORTS::shift(
  Whole document, VIEWPORT::Point by, VIEWPORT::Size old) {
  auto &kept = stands()[document];
  for (Whole region = 0; region < SPLIT::REGIONS; ++region) {
    Stand &stand = kept[region];
    const Flag shows =
      PRESS::GET::shown(region) && REGIONS::GET::document(region) == document;
    if (stand.fitted && shows) stand = ::loose(region, old, stand.grown);
    if (!stand.fitted)
      stand.middle = {stand.middle.x + by.x, stand.middle.y + by.y};
  }
}

void PHOTO::VIEWS::VIEWPORTS::fit(Whole document) { stands()[document] = {}; }

auto PHOTO::VIEWS::VIEWPORTS::GET::aired(Whole region) -> VIEWPORT::Span {
  const auto [w, h] = screen(region);
  return {std::max(w - ::AIR * 2.0f, 1.0f), std::max(h - ::AIR * 2.0f, 1.0f)};
}
