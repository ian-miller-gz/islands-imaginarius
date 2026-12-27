// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.viewports.hpp"

#include "../session.hpp"
#include "views.regions.hpp"
#include "views.room.hpp"
#include "views.surface.hpp"
#include "views.viewports.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using VIEWPORT::Point;
using VIEWPORT::Stand;

constexpr Float HALF = 0.5f;

auto size(Whole region) -> PICTURE::Size {
  return SURFACE::GET::shown(REGIONS::GET::document(region)).size;
}

const Flag filed =
  SESSION::DOCUMENTS::offer({.name = "viewports", .closed = [](Whole document) {
                               VIEWPORTS::stands().erase(document);
                             }});

}  // namespace

auto PHOTO::VIEWS::VIEWPORTS::stands() -> Stands & {
  static Stands kept;
  return kept;
}

void PHOTO::VIEWS::VIEWPORTS::stand(Whole region, const Stand &stand) {
  const Whole document = REGIONS::GET::document(region);
  if (document == 0 || region >= SPLIT::REGIONS) return;
  Stand &kept = stands()[document][region];
  kept = stand;
  kept.middle = VIEWPORT::walled(stand.middle, ::size(region));
}

void PHOTO::VIEWS::VIEWPORTS::zoom(Whole region, Point at, Float scale) {
  Stand now = GET::standing(region);
  const VIEWPORT::Span screen = GET::screen(region);
  now.middle = VIEWPORT::middle(GET::window(region).from, screen, now.scale);
  stand(region, VIEWPORT::about(now, at, scale));
}

void PHOTO::VIEWS::VIEWPORTS::zoom(Whole region, Float scale) {
  stand(region, {VIEWPORT::held(scale), GET::standing(region).middle, false});
}

void PHOTO::VIEWS::VIEWPORTS::pan(Whole region, Point by) {
  const Stand now = GET::standing(region);
  const Point middle{now.middle.x + by.x, now.middle.y + by.y};
  stand(region, {now.scale, middle, false});
}

auto PHOTO::VIEWS::VIEWPORTS::GET::standing(Whole region) -> Stand {
  const Whole document = REGIONS::GET::document(region);
  if (document == 0 || region >= SPLIT::REGIONS) return {.scale = 1.0f};
  const PICTURE::Size size = ::size(region);
  const auto at = stands().find(document);
  const Stand kept = at == stands().end() ? Stand{} : at->second[region];
  if (!kept.fitted)
    return {kept.scale, VIEWPORT::walled(kept.middle, size), false};
  return {
    VIEWPORT::fit(size, aired(region), kept.grown),
    {Float(size.w) * ::HALF, Float(size.h) * ::HALF},
    true,
    kept.grown};
}

auto PHOTO::VIEWS::VIEWPORTS::GET::screen(Whole region) -> VIEWPORT::Span {
  const auto body = SPLIT::GET::body(region);
  return {body.w, body.h};
}

auto PHOTO::VIEWS::VIEWPORTS::GET::window(Whole region) -> VIEWPORT::Window {
  const auto [x, y, w, h] = SPLIT::GET::body(region);
  if (REGIONS::GET::document(region) == 0 || w <= 0.0f || h <= 0.0f) return {};
  const Stand now = standing(region);
  const Float scale = now.scale;
  const Point from =
    VIEWPORT::settled(VIEWPORT::pan(now, {w, h}), {x, y}, scale);
  return {from, {from.x + w / scale, from.y + h / scale}};
}

auto PHOTO::VIEWS::VIEWPORTS::GET::at(Whole region, Float x, Float y) -> Point {
  const auto spot = ROOM::placed({x, y, 0.0f, 0.0f});
  const auto body = SPLIT::GET::body(region);
  const Float scale = standing(region).scale;
  const Point from = window(region).from;
  return {
    from.x + (spot.x - body.x) / scale, from.y + (spot.y - body.y) / scale};
}
