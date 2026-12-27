// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.hpp"

namespace PHOTO::RECIPE::CURVE {

constexpr Whole MOST = 14;

struct Knot {
  Float in = 0, out = 0;
  auto operator==(const Knot &) const -> Flag = default;
};

using Knots = Vector<Knot>;

auto knots(const SHEET::Values &values, Whole at) -> Knots;

void put(SHEET::Values &values, Whole at, const Knots &knots);

struct Spline {
  Knots knots;
  Vector<Float> bends;
};

auto spline(Knots knots) -> Spline;

auto at(const Spline &spline, Float in) -> Float;

auto near(const Knots &knots, Knot place, Float reach) -> Whole;

auto added(const Knots &knots, Knot place) -> Knots;

auto moved(const Knots &knots, Whole knot, Knot place) -> Knots;

auto without(const Knots &knots, Whole knot) -> Knots;

}  // namespace PHOTO::RECIPE::CURVE
