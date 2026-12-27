// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <functional>

#include "picture.cover.hpp"

namespace PHOTO::PICTURE {

auto settled(const Shade &shade, Size inside) -> Shade;

auto room(Size size, Whole tile) -> Size;

auto covered(
  Size size, Channel rest, const std::function<Shade(Whole tile)> &made)
  -> Cover;

auto cells(const Shade &shade) -> const Cells &;

}  // namespace PHOTO::PICTURE
