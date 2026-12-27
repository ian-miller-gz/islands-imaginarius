// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.blur.hpp"

namespace PHOTO::RECIPE::SURFACE {

struct Reach {
  Float radius = 0;
  Float width = 0;
};

struct Source {
  PICTURE::Window window;
  Vector<Float> levels;
  const Vector<Float> &alpha;
};

auto need(const PICTURE::Window &window, const Reach &reach) -> PICTURE::Window;

auto direct(
  const Source &from, const Reach &reach, const PICTURE::Window &window)
  -> Vector<Float>;

auto gridded(
  const Source &from, const Reach &reach, const PICTURE::Window &window)
  -> Vector<Float>;

}  // namespace PHOTO::RECIPE::SURFACE
