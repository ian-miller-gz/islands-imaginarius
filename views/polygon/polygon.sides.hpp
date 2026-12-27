// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../tools.hpp"

namespace PHOTO::VIEWS::POLYGON {

auto crossing(PICTURE::Spot at) -> PICTURE::Spot;

auto straight(PICTURE::Spot from, PICTURE::Spot to) -> PICTURE::Spot;

auto sides(const Vector<PICTURE::Spot> &corners, PICTURE::Size size)
  -> PICTURE::Mask;

}  // namespace PHOTO::VIEWS::POLYGON
