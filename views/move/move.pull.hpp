// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "move.hpp"

namespace PHOTO::VIEWS::MOVE {

struct Pulled {
  PRESS::Pull press;
  PICTURE::Cell from;
  TOOLS::POSE::Wish wish;
  Flag opened = false;
};

auto pull() -> Pulled &;

auto gone(const Pulled &now) -> PICTURE::Cell;

auto drop() -> Flag;

}  // namespace PHOTO::VIEWS::MOVE
