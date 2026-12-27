// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <span>

#include "recipe.stops.hpp"

namespace PHOTO::RECIPE::GRADIENT {

constexpr STRING::Hot NAME = "gradient";

enum Form { LINEAR, RADIAL, ANGLE, REFLECTED, DIAMOND };

struct Ends {
  Float ax = 0, ay = 0, bx = 0, by = 0;
  auto operator==(const Ends &) const -> Flag = default;
};

void places(
  Form form, const Ends &ends, Float x, Float y, std::span<Float> row);

auto place(Form form, const Ends &ends, Float x, Float y) -> Float;

struct Shades {
  static constexpr Whole STEPS = 4096;
  std::array<std::array<Float, STEPS + 2>, 4> channels{};
};

auto shades(const STOPS::Ramp &ramp, Flag reverse, Flag clear) -> Shades;

void lay(
  const Shades &shades, Form form, const Ends &ends, Flag dither, Field &to);

}  // namespace PHOTO::RECIPE::GRADIENT
