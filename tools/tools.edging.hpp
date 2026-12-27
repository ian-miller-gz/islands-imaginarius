// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../work.hpp"
#include "tools.paint.hpp"

namespace PHOTO::TOOLS::EDGING {

constexpr Float WIDEST = 250;

enum Side { INSIDE, CENTRE, OUTSIDE };

struct Look {
  Float width = 3;
  Side side = CENTRE;
  PICTURE::Colour colour;
  PICTURE::Blend blend = PICTURE::NORMAL;
  PICTURE::Channel opacity = PALETTE::WHOLE;
  auto operator==(const Look &) const -> Flag = default;
};

auto shape(const PICTURE::Picture &picture) -> PICTURE::Cover;

auto cost(const PICTURE::Cover &shape, const Look &look) -> Whole;

auto stroked(
  const PICTURE::Picture &picture, const PICTURE::Cover &shape,
  const Look &look, const WORK::Share &share) -> PICTURE::Picture;

}  // namespace PHOTO::TOOLS::EDGING
