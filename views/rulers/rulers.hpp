// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../ruler.hpp"
#include "../../views.hpp"
#include "../views.rulers.hpp"
#include "../views.snap.hpp"

namespace PHOTO::VIEWS::RULERS {

constexpr STRING::Hot NORTH = "ruler.north", WEST = "ruler.west";

struct Hand {
  Whole region = 0, document = 0;
  PICTURE::Guide guide;
  Flag upright = false;
  Whole place = NONE;
  Flag inside = false;
};

auto hand() -> Hand &;

void carry(VIEWPORT::Point at, const INPUT::Chord &held);

void drop();

auto apart() -> Float;

}  // namespace PHOTO::VIEWS::RULERS
