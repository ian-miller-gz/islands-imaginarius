// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../composite.hpp"

namespace PHOTO::TOOLS::QUICK {

struct Stroke {
  Vector<PICTURE::Spot> spots;
  Float size = 30;
  Float firm = 0.5f;
  Flag taken = false;
};

auto level(const Stroke &stroke, PICTURE::Size size) -> Whole;

auto grown(
  const COMPOSITE::Levels &levels, const PICTURE::Selection &standing,
  const Stroke &stroke, Flag shown, const WORK::Share &share) -> PICTURE::Cover;

}  // namespace PHOTO::TOOLS::QUICK
