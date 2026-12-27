// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../recipe.hpp"

namespace PHOTO::VIEWS::VALUES::MIXED {

using Heights = std::array<Float, 256>;

auto heights(const RECIPE::Count &count) -> std::array<Heights, 3>;

using Inks = std::array<PICTURE::Colour, 8>;

auto inks(const std::array<PICTURE::Colour, 3> &own, PICTURE::Colour all)
  -> Inks;

void columns(
  RECIPE::CHART::Image &image, const RECIPE::CHART::Box &box,
  const std::array<Heights, 3> &heights, const Inks &inks);

}  // namespace PHOTO::VIEWS::VALUES::MIXED
