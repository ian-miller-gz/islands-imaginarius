// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../recipe.hpp"
#include "tools.clone.hpp"

namespace PHOTO::TOOLS::FOCUS {

auto around(
  const PICTURE::SEARCH::Reader &reader, PICTURE::Size size, Whole tile,
  Whole margin) -> RECIPE::Field;

auto blurred(PICTURE::SEARCH::Reader reader, PICTURE::Size size, Float strength)
  -> Source;

auto sharpened(
  PICTURE::SEARCH::Reader reader, PICTURE::Size size, Float strength) -> Source;

}  // namespace PHOTO::TOOLS::FOCUS
