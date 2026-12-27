// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.reader.hpp"

namespace PHOTO::RECIPE {

auto halved(PICTURE::Size size, Whole coarser) -> PICTURE::Size;

auto pixel(Reader &from, Whole coarser, Integer x, Integer y) -> const Lane &;

}  // namespace PHOTO::RECIPE
