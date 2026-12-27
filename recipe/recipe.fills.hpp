// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../path.hpp"
#include "recipe.gradient.hpp"

namespace PHOTO::RECIPE::FILLS {

constexpr STRING::Hot SOLID = "fill.solid", GRADIENT = "fill.gradient";

auto solid(PICTURE::Colour colour) -> PICTURE::Rule;

auto colour(const PICTURE::Recipe &recipe) -> PICTURE::Colour;

auto ends(const PICTURE::Recipe &recipe, PICTURE::Size size)
  -> RECIPE::GRADIENT::Ends;

auto turned(const PICTURE::Rule &rule, const PATH::Turn &turn) -> PICTURE::Rule;

}  // namespace PHOTO::RECIPE::FILLS
