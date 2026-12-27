// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../views.hpp"

namespace PHOTO::VIEWS::BRUSH {

constexpr STRING::Hot WIDE = "brush", PENCIL = "pencil", ERASER = "eraser";

auto past(const STROKE::Press &press) -> TOOLS::Source;

}  // namespace PHOTO::VIEWS::BRUSH
