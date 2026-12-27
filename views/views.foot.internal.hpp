// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>

#include "views.foot.hpp"

namespace PHOTO::VIEWS::FOOT {

constexpr Whole READINGS = 4, RANKS = 4;

struct Said {
  std::array<String, READINGS> readings;
  std::array<String, RANKS> notes;
  Flag refused = false;
};

void lay(const Said &said);

}  // namespace PHOTO::VIEWS::FOOT
