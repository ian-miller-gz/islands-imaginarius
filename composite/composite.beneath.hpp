// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../recipe.hpp"
#include "../work.hpp"
#include "composite.hpp"

namespace PHOTO::COMPOSITE {

auto beneath(const PICTURE::Picture &picture, Whole layer) -> PICTURE::Picture;

auto counted(
  const PICTURE::Picture &picture, Flag shown, const WORK::Share &share,
  RECIPE::Count &sum) -> Flag;

}  // namespace PHOTO::COMPOSITE
