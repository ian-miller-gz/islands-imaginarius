// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../recipe.hpp"

namespace PHOTO::VIEWS::VALUES::SAMPLE {

enum Pipette { NOTHING, BLACK, GREY, WHITE };

auto levels(SHEET::Values values, Pipette pipette, PICTURE::Colour colour)
  -> SHEET::Values;

auto range(PICTURE::Colour colour) -> Whole;

auto tone(PICTURE::Colour colour, Whole channel) -> Float;

}  // namespace PHOTO::VIEWS::VALUES::SAMPLE
