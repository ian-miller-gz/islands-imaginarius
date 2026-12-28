// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "tools.shape.hpp"

namespace PHOTO::TOOLS::SHAPE {

struct Span {
  Wide from = 0, to = 0;
};

struct Band {
  Span whole, hole;
};

auto masked(const Vector<Band> &bands, Wide north, PICTURE::Size size)
  -> PICTURE::Mask;

auto held(PICTURE::Cell cell) -> PICTURE::Cell;

}  // namespace PHOTO::TOOLS::SHAPE
