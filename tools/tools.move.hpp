// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PHOTO::TOOLS::MOVE {

auto held(Wide x, Wide y, Flag straight) -> PICTURE::Cell;

auto walled(PICTURE::Cell by, const PICTURE::Window &box, PICTURE::Size picture)
  -> PICTURE::Cell;

auto outermost(const PICTURE::Picture &picture, Whole layer) -> Whole;

}  // namespace PHOTO::TOOLS::MOVE
