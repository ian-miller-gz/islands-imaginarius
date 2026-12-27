// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.surface.sight.hpp"

#include <algorithm>
#include <cmath>

#include "../session.hpp"
#include "views.regions.hpp"
#include "views.surface.internal.hpp"
#include "views.viewports.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr Float NEAR = 1.0001f;

}  // namespace

auto PHOTO::VIEWS::SURFACE::level(Float scale) -> Whole {
  Whole level = 0;
  while (level < COMPOSITE::HALVES && scale * 2.0f <= ::NEAR) {
    scale *= 2.0f;
    ++level;
  }
  return level;
}

auto PHOTO::VIEWS::SURFACE::GET::sight(Whole region) -> Sight {
  const Whole document = REGIONS::GET::document(region);
  const VIEWPORT::Window window = VIEWPORTS::GET::window(region);
  const Float wide = window.to.x - window.from.x;
  if (document == 0 || wide <= 0.0f) return {};
  const Whole level = SURFACE::level(VIEWPORTS::GET::screen(region).w / wide);
  const Float by = 1.0f / Float(Whole{1} << level);
  const auto &[from, to] = window;
  return {
    document, level,
    VIEWPORT::whole(
      {{from.x * by, from.y * by}, {to.x * by, to.y * by}},
      COMPOSITE::halved(GET::shown(document).size, level))};
}
