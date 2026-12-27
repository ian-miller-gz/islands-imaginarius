// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"
#include "convert.share.hpp"

namespace PHOTO::CONVERT {

struct Cut {
  PICTURE::Tiles tiles;
  Flag clear = false;
};

auto cut(const Byte *rgba, PICTURE::Size stored, Whole turn, const Share &share)
  -> Cut;

}  // namespace PHOTO::CONVERT
