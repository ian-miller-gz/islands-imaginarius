// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>
#include <string_view>

#include "../../recipe.hpp"
#include "values.hpp"

namespace PHOTO::VIEWS::VALUES::CHART {

using Paint = std::function<void(RECIPE::CHART::Image &image, Float unit)>;

void lay(
  GFX::Pass &pass, const GFX::Viewport &place, STRING::Hot name, Whole stamp,
  const Paint &paint);

struct Hand {
  Float x = 0, y = 0;
  Float wide = 0, deep = 0;
  Flag pressed = false, held = false, lifted = false;
};
auto hand(STRING::Hot page, STRING::Hot board) -> Hand;

auto ink(STRING::Hot style) -> PICTURE::Colour;

auto stamp(Whole turn, Whole page, const SHEET::Values &values) -> Whole;

}  // namespace PHOTO::VIEWS::VALUES::CHART
