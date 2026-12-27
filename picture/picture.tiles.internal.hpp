// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "picture.tiles.hpp"

namespace PHOTO::PICTURE {

auto shared(std::shared_ptr<Pixels> pixels) -> Tile;

auto gathered(const Tiles &tiles, Cell from) -> Tile;

}  // namespace PHOTO::PICTURE
