// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "icons.hpp"

namespace PHOTO::ICONS {

void bend(Line &line, Spot first, Spot second, Spot end);

void turn(Line &line, Spot centre, Spot radii, Float from, Float to);

auto away(const Path &path, Spot spot) -> Float;

auto within(const Path &path, Spot spot) -> Flag;

}  // namespace PHOTO::ICONS
