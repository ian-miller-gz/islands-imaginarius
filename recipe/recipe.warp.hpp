// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.reader.hpp"

namespace PHOTO::RECIPE {

constexpr Whole COARSEST = 6;

auto pixel(Reader &from, Integer x, Integer y) -> Lane;

void filled(Field &to, const std::function<Lane(Integer x, Integer y)> &act);

struct Spot {
  Float x = 0, y = 0;
  auto operator==(const Spot &) const -> Flag = default;
};

using Warp = std::function<Spot(Spot at)>;

auto warped(Warp warp) -> Gather;

struct Oval {
  Spot middle, half;
};
auto oval(const PICTURE::Window &bounds) -> Oval;

struct Seat {
  Spot from;
  Float radius = 0;
};
auto seat(const Oval &oval, Spot at) -> Seat;

auto moved(const Oval &oval, Spot at, Spot from, Spot to) -> Spot;

auto pinched(Float radius, Float amount) -> Float;
auto swelled(Float radius, Float amount) -> Float;

auto drawn(
  const PICTURE::Window &bounds, Float amount,
  auto (*act)(Float radius, Float amount)->Float) -> Warp;

}  // namespace PHOTO::RECIPE
