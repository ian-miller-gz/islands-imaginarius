// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cstdint>

#include "tools.liquify.hpp"

namespace PHOTO::TOOLS::LIQUIFY {

struct Look {
  PICTURE::Picture before, shown;
  Vector<std::uint64_t> marks;
  Whole version = 0;
};

auto look(const PICTURE::Picture &before) -> Look;

void follow(
  Look &look, const Mesh &mesh, const Vector<Whole> &tiles,
  const WORK::Share &share);

}  // namespace PHOTO::TOOLS::LIQUIFY
