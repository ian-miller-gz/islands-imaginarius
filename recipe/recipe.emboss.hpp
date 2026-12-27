// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.hpp"

namespace PHOTO::RECIPE::EMBOSS {

struct Slope {
  Float x = 0, y = 0, amount = 1;
};

void lay(const Field &from, const Slope &slope, Field &to);

}  // namespace PHOTO::RECIPE::EMBOSS
