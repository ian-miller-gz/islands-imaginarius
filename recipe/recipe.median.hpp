// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.reader.hpp"

namespace PHOTO::RECIPE::MEDIAN {

constexpr Whole DIRECT = 32;

void laid(const Field &from, Whole radius, Field &to);

void gathered(Reader &from, Float radius, Field &to);

}  // namespace PHOTO::RECIPE::MEDIAN
