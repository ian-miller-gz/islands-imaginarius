// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.stops.hpp"

namespace PHOTO::RECIPE::READ {

auto colour(const PICTURE::Recipe &recipe, STRING::Hot field) -> TONE::Three;

auto ramp(const PICTURE::Recipe &recipe, STRING::Hot field) -> STOPS::Ramp;

auto three(const PICTURE::Recipe &recipe, Whole page) -> TONE::Three;

auto part(const PICTURE::Recipe &recipe, STRING::Hot field, Whole page = 0)
  -> Float;

auto ticked(const PICTURE::Recipe &recipe, STRING::Hot field) -> Flag;

}  // namespace PHOTO::RECIPE::READ
