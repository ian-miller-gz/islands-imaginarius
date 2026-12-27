// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.reader.hpp"

namespace PHOTO::RECIPE::SHADOWS {

struct Lift {
  Float shadows = 0, highlights = 0;
  Float tone = 0.5f;
  Float colour = 0;
};

auto light(Reader &from, const Field &sharp, Float radius) -> Vector<Float>;

void lift(
  const Vector<Float> &light, const Field &from, const Lift &by, Field &to);

}  // namespace PHOTO::RECIPE::SHADOWS
