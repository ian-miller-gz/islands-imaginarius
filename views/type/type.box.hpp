// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "type.hpp"

namespace PHOTO::VIEWS::TYPING {

struct Side {
  Flag fresh = false;
  Wide side = 0;
  PATH::Point from;
  PICTURE::Rule start;

  explicit operator bool() const { return fresh || side != 0; }
};

auto side(PATH::Point at, double around) -> Wide;

auto within(PATH::Point at, double around) -> Flag;

void pulled(const Side &side, PATH::Point to, double around);

auto corners() -> Vector<PATH::Point>;

}  // namespace PHOTO::VIEWS::TYPING
