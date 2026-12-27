// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PHOTO::TOOLS::MODIFY {

enum Act { FEATHER, EXPAND, CONTRACT, SMOOTH, BORDER };

using Share = PICTURE::DISTANCE::Share;

auto modified(
  const PICTURE::Cover &cover, Act act, Float by, const Share &share)
  -> PICTURE::Cover;

auto feathered(const PICTURE::Cover &cover, Float radius, const Share &share)
  -> PICTURE::Cover;

}  // namespace PHOTO::TOOLS::MODIFY
