// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>

#include "../session.hpp"
#include "views.colour.hands.hpp"

namespace PHOTO::VIEWS::COLOUR {

struct Standing {
  Subject subject;
  Mark first, mark;
  Flag stands = false, asked = false;
  Flag kept = true;
  Subject wanted;
  Kind aimed = FIRST;
  std::array<Mark, SWATCH> hands;
  Frames frames;
  PHOTO::PALETTE::Colour told;
};

auto state() -> Standing &;

auto swatch(const Subject &subject) -> PHOTO::PALETTE::Swatch;

}  // namespace PHOTO::VIEWS::COLOUR
