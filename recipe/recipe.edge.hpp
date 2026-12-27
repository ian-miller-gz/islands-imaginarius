// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>
#include <optional>

#include "recipe.blur.hpp"

namespace PHOTO::RECIPE::EDGE {

using BLUR::Plane;

struct Shape {
  PICTURE::Size size;
  std::function<PICTURE::Shade(Whole tile)> at;
  Flag turned = false;
};

auto cut(const Shape &shape, const PICTURE::Window &window) -> Plane;

auto even(const Shape &shape, const PICTURE::Window &window)
  -> std::optional<Float>;

auto grown(const Plane &plane, Float by, Whole rim = 0) -> Plane;

struct Soft {
  Float x = 0, y = 0;
  Float grown = 0;
  Float sigma = 0;
};

auto reach(const Soft &soft) -> Whole;

auto soft(const Shape &shape, const PICTURE::Window &window, const Soft &soft)
  -> Plane;

}  // namespace PHOTO::RECIPE::EDGE
