// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>

#include "views.ants.hpp"

namespace PHOTO::VIEWS::ANTS {

constexpr Whole SLOTS = LOOSE + 1;

struct Line {
  PICTURE::Selection mask;
  PICTURE::Mask drawn;
  GFX::Handle texture = GFX::NONE;
  PICTURE::Cell at;
  Flag shown = false;
};

auto lines() -> Map<Whole, std::array<Line, SLOTS>> &;

auto carry(Line &line, const PICTURE::Selection &mask) -> Whole;

}  // namespace PHOTO::VIEWS::ANTS
