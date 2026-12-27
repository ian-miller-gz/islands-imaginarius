// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "picture.hpp"

namespace PHOTO::PICTURE {

auto target(const Picture &picture, Whole tile) -> Tile;

auto weight(const Picture &picture, Whole tile) -> Shade;

auto mixed(
  const Picture &picture, Whole tile, const Tile &made, const Shade &by)
  -> Tile;

auto put(const Picture &picture, const Vector<Patch> &patches) -> Picture;

}  // namespace PHOTO::PICTURE
