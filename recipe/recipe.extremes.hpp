// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.hpp"

namespace PHOTO::RECIPE::EXTREMES {

enum Which { MOST, LEAST };

void laid(const Field &from, Whole radius, Which which, Field &to);

}  // namespace PHOTO::RECIPE::EXTREMES
