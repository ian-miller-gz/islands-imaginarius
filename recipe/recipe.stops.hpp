// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.tone.hpp"

namespace PHOTO::RECIPE::STOPS {

struct Stop {
  Float place = 0;
  TONE::Three colour;
};

struct Veil {
  Float place = 0, opacity = 100;
};

struct Ramp {
  Vector<Stop> stops;
  Vector<Veil> veils;
};

auto ramp(const SHEET::Values &values, Whole at) -> Ramp;

void put(SHEET::Values &values, Whole at, const Ramp &ramp);

auto colours(const Ramp &ramp) -> std::array<TONE::Three, 257>;

auto sorted(Ramp ramp) -> Ramp;

auto colour(const Ramp &ramp, Float place) -> TONE::Three;

auto opacity(const Ramp &ramp, Float place) -> Float;

}  // namespace PHOTO::RECIPE::STOPS
