// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.warp.hpp"

namespace PHOTO::RECIPE {

auto crystals(Float cell, std::uint32_t seed) -> Gather;

auto screened(Float radius) -> Gather;

auto dotted(Float part) -> Float;

}  // namespace PHOTO::RECIPE
