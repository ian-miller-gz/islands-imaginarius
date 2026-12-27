// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.hpp"

namespace PHOTO::RECIPE::VIGNETTE {

struct Oval {
  Float x = 0, y = 0, wide = 1, deep = 1;
  Float square = 0, start = 0, span = 1;
};

auto oval(
  const PICTURE::Window &bounds, Float midpoint, Float roundness, Float feather)
  -> Oval;

auto weight(const Oval &oval, Float x, Float y) -> Float;

void lay(const Field &from, const Oval &oval, Float amount, Field &to);

}  // namespace PHOTO::RECIPE::VIGNETTE
