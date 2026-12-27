// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PHOTO::COMPOSITE::SEEN {

struct Kept {
  PICTURE::Tiles black, white;
  PICTURE::Tiles tint;
  PICTURE::Colour colour;
  PICTURE::Selection source, rest;
};

auto grey(
  const PICTURE::Picture &picture, const PICTURE::Selection &cover, Kept &kept)
  -> PICTURE::Picture;

auto film(
  const PICTURE::Picture &picture, const PICTURE::Selection &cover,
  PICTURE::Colour colour, Kept &kept) -> PICTURE::Picture;

}  // namespace PHOTO::COMPOSITE::SEEN
