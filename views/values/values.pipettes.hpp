// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "values.chart.hpp"
#include "values.pick.hpp"

namespace PHOTO::VIEWS::VALUES::PIPETTES {

constexpr Float ROW = 24.0f;

auto turn(STRING::Hot page, CHART::Hand hand, Standing &standing) -> Told;

auto held(STRING::Hot page) -> SAMPLE::Pipette;

void draw(RECIPE::CHART::Image &image, Float unit, SAMPLE::Pipette held);

}  // namespace PHOTO::VIEWS::VALUES::PIPETTES
