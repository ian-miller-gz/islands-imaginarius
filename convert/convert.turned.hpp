// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "convert.raster.hpp"

namespace PHOTO::CONVERT {

struct Way {
  PICTURE::Size seen;
  Integer from = 0, right = 1, down = 0;
};

auto way(PICTURE::Size stored, Whole turn) -> Way;

auto turned(Raster raster, Whole turn) -> Raster;

}  // namespace PHOTO::CONVERT
