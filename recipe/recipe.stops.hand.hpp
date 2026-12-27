// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.stops.hpp"

namespace PHOTO::RECIPE::STOPS {

constexpr Whole MOST = 16;
constexpr Whole LEAST = 2;

enum Kind { COLOURS, VEILS };

struct Held {
  Ramp ramp;
  Whole stop = NONE;
};

auto count(const Ramp &ramp, Kind kind) -> Whole;

auto place(const Ramp &ramp, Kind kind, Whole stop) -> Float;

auto near(const Ramp &ramp, Kind kind, Float place, Float within) -> Whole;

auto added(const Ramp &ramp, Kind kind, Float place) -> Held;

auto moved(const Ramp &ramp, Kind kind, Whole stop, Float place) -> Held;

auto removed(const Ramp &ramp, Kind kind, Whole stop) -> Held;

}  // namespace PHOTO::RECIPE::STOPS
