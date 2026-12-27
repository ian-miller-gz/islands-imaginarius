// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.hpp"

namespace PHOTO::RECIPE::CLOUDS {

struct Octave {
  Float scale = 1;
  Float height = 1;
  Integer wide = 0, deep = 0;
  std::uint32_t seed = 0;
};

void add(
  const Octave &octave, const PICTURE::Window &window, Vector<Float> &to);

auto laid(const PICTURE::Window &window, const Place &place, Whole seed)
  -> Vector<Float>;

}  // namespace PHOTO::RECIPE::CLOUDS
