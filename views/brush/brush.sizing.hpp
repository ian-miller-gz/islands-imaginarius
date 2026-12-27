// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "brush.hpp"

namespace PHOTO::VIEWS::SIZING {

struct Hand {
  Flag down = false;
  VIEWPORT::Point at;
};

auto hand() -> Hand;

}  // namespace PHOTO::VIEWS::SIZING
