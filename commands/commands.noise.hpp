// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PHOTO::COMMANDS {

auto noise(PICTURE::Size size, Whole seed, Flag sheer) -> PICTURE::Tiles;

}  // namespace PHOTO::COMMANDS
