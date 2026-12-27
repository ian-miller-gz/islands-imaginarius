// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "bake.hpp"

namespace PHOTO::BAKE {

auto reader(const PICTURE::Picture &picture, const RECIPE::Place &place)
  -> RECIPE::Reader;

}  // namespace PHOTO::BAKE
