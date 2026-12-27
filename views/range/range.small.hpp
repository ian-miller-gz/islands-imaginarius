// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "range.hpp"

namespace PHOTO::VIEWS::RANGE {

struct Small {
  Whole number = 0;
  Whole level = 0;
  PICTURE::Picture picture;
  LIKE::Rule made;
  Flag chosen = false;
  Flag stands = false;
  Flag owes = false;
  Vector<Byte> rows;
};

auto small() -> Small &;

auto followed() -> Flag;

void reduce(const LIKE::Rule &rule);

}  // namespace PHOTO::VIEWS::RANGE
