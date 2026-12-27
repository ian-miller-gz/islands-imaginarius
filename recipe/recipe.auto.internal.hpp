// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.auto.hpp"

namespace PHOTO::RECIPE::AUTO {

constexpr Whole LIGHT = 3;

struct Page {
  Ends ends;
  Float middle = 1;
};

auto levels(const std::array<Page, 4> &pages) -> SHEET::Values;

auto joined(const Count &count) -> Ends;

auto held(Float value, Float least, Float most) -> Float;

}  // namespace PHOTO::RECIPE::AUTO
