// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>

#include "../../palette.hpp"
#include "../../tools.hpp"

namespace PHOTO::VIEWS::BRUSH {

struct Ready {
  STRING::Hot name = "";
  TOOLS::STROKE::Tip tip;
};

auto ready() -> const std::array<Ready, 12> &;

auto sampled(PICTURE::Size size, const TOOLS::STROKE::Tip &tip)
  -> PICTURE::Cover;

auto dabbed(PICTURE::Size size, const TOOLS::STROKE::Tip &tip)
  -> PICTURE::Cover;

void inked(
  Vector<Byte> &rows, Whole wide, Whole x, Whole y, const PICTURE::Cover &cover,
  PHOTO::PALETTE::Colour ink);

}  // namespace PHOTO::VIEWS::BRUSH
