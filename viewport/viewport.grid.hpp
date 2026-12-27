// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "viewport.hpp"

namespace PHOTO::VIEWPORT::GRID {

constexpr Whole LEAST = 8;

struct Count {
  Whole across = 0, down = 0;
  auto operator==(const Count &) const -> Flag = default;
};

auto pixels(Float scale) -> Flag;

auto cells(const PICTURE::Lattice &cell, Float scale) -> Flag;

auto lines(Size picture, const PICTURE::Lattice &cell) -> Count;

auto held(PICTURE::Lattice cell) -> PICTURE::Lattice;

}  // namespace PHOTO::VIEWPORT::GRID
