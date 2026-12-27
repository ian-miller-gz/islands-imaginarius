// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.count.hpp"

namespace PHOTO::RECIPE::AUTO {

constexpr Float CLIP = 0.001f;

struct Ends {
  Whole low = 0, high = 255;
};

auto ends(const std::array<Whole, 256> &channel) -> Ends;

auto flat(const std::array<Whole, 256> &channel) -> Flag;

auto stretched(const std::array<Whole, 256> &channel, const Ends &ends)
  -> Float;

auto middle(Float mean, Float wanted) -> Float;

auto tone(const Count &count) -> SHEET::Values;

auto contrast(const Count &count) -> SHEET::Values;

auto colour(const Count &count) -> SHEET::Values;

auto button(const Count &count) -> SHEET::Values;

auto bent(const Count &count) -> SHEET::Values;

}  // namespace PHOTO::RECIPE::AUTO
