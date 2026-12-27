// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.edge.hpp"

namespace PHOTO::RECIPE::EDGE {

constexpr Float LEAST = 0.001f;

auto held(const PICTURE::Window &window, PICTURE::Size size) -> PICTURE::Window;

auto coarse(const Shape &shape, const PICTURE::Window &window, Whole times)
  -> Plane;

namespace WIDE {
auto reach(const Soft &soft) -> Whole;
auto soft(const Shape &shape, const PICTURE::Window &window, const Soft &soft)
  -> Plane;

auto met(const PICTURE::Window &window, const Soft &soft, Float side)
  -> PICTURE::Window;

void laid(
  const Plane &squares, PICTURE::Cell from, const PICTURE::Window &window,
  const Soft &soft, Float side, Plane &to);
}  // namespace WIDE

struct Arch {
  int x = 0, y = 0;
  double key = 0, from = 0;
};

auto dropped(const Plane &plane, int far) -> Vector<int>;

void raised(Vector<Arch> &arches, int x, int row, int y);

}  // namespace PHOTO::RECIPE::EDGE
