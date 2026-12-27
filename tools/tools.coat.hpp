// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"
#include "../work.hpp"

namespace PHOTO::TOOLS::COAT {

auto added(
  const PICTURE::Picture &picture, const PICTURE::Rule &rule,
  const String &title, const WORK::Share &share) -> PICTURE::Picture;

auto remade(
  const PICTURE::Picture &picture, const PICTURE::Rule &rule,
  const WORK::Share &share) -> PICTURE::Picture;

auto tiles(
  PICTURE::Size size, const PICTURE::Rule &rule, const WORK::Share &share)
  -> PICTURE::Tiles;

}  // namespace PHOTO::TOOLS::COAT
