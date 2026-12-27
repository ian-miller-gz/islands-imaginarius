// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../path.hpp"

namespace PHOTO::TOOLS::FIGURE {

struct Manner {
  Flag even = false;
  Flag centred = false;
};

struct Box {
  double x = 0, y = 0, w = 0, h = 0;
  auto operator==(const Box &) const -> Flag = default;
};

auto boxed(PATH::Point from, PATH::Point to, Manner manner) -> Box;

auto lined(PATH::Point from, PATH::Point to, Manner manner, double thick)
  -> Box;

}  // namespace PHOTO::TOOLS::FIGURE
