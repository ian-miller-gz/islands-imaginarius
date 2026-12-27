// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../viewport.hpp"

namespace PHOTO::TOOLS::BRUSH {

constexpr Whole MOST = 64;

using Point = VIEWPORT::Point;

auto seat(Point at, Whole size) -> PICTURE::Cell;

}  // namespace PHOTO::TOOLS::BRUSH
