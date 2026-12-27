// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"
#include "../work.hpp"

namespace PHOTO::VIEWS::SELECTION {

auto alpha(const PICTURE::Tiles &tiles, const WORK::Share &share)
  -> PICTURE::Cover;

auto standing(const PICTURE::Picture &picture) -> PICTURE::Cover;

auto faint(const PICTURE::Cover &cover) -> Flag;

}  // namespace PHOTO::VIEWS::SELECTION
