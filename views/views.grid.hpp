// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PHOTO::VIEWS::GRID {

struct Shown {
  Flag pixels = true, cells = false;
};

namespace GET {

auto drawn(Whole region) -> Shown;

}  // namespace GET

}  // namespace PHOTO::VIEWS::GRID
