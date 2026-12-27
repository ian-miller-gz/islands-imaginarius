// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "tools.liquify.internal.hpp"

namespace PHOTO::TOOLS::LIQUIFY {

struct Weights {
  std::array<Float, 257> table{};
};

struct Work {
  Tip tip;
  Dab dab;
  Weights weights;
  Plane plane;
};

auto moved(const Work &work, PICTURE::Cell first, Nodes &nodes) -> Flag;

}  // namespace PHOTO::TOOLS::LIQUIFY
