// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.chart.hpp"

namespace PHOTO::RECIPE::CHART {

struct Touched {
  Whole west = 0, north = 0, east = 0, south = 0;
};

auto touched(const Image &image, const Box &box) -> Touched;

void laid(
  Image &image, Whole x, Whole y, PICTURE::Colour ink, Float part = 1.0f);

}  // namespace PHOTO::RECIPE::CHART
