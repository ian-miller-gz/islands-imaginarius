// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../cartridge.hpp"

namespace PHOTO::RULER {

constexpr Float DEEP = 18.0f;
constexpr Float APART = 60.0f;

struct Tick {
  Float at = 0.0f;
  Whole deep = 0;
  Integer number = 0;
};

auto pace(Float scale, Float least) -> Whole;

auto step(Whole pace) -> Whole;

auto ticks(Float from, Float length, Float scale, Float least) -> Vector<Tick>;

}  // namespace PHOTO::RULER
