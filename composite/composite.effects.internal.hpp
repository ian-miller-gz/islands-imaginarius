// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../recipe.hpp"
#include "composite.effects.hpp"

namespace PHOTO::COMPOSITE::EFFECTS {

auto covered(
  const PICTURE::Tile &tile, const PICTURE::Shade &mask,
  PICTURE::Channel density) -> PICTURE::Shade;

auto opaque(const PICTURE::Tile &tile) -> PICTURE::Tile;

struct Cut {
  PICTURE::Shade shape;
  Float fill = 1.0f;
  Whole w = 0, h = 0;
};

auto cut(const RECIPE::EDGE::Plane &plane, const Cut &cut) -> PICTURE::Shade;

auto shaded(const RECIPE::EDGE::Plane &plane) -> PICTURE::Shade;

auto fresh(const Source &source, Whole tile) -> Made;

}  // namespace PHOTO::COMPOSITE::EFFECTS
