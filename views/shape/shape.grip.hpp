// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "shape.hpp"

namespace PHOTO::VIEWS::SHAPE {

namespace RESHAPE = TOOLS::RESHAPE;

struct Handle {
  Whole document = 0;
  Whole layer = 0;
  RESHAPE::Grip grip;
  PICTURE::Rule start, rule;
  Flag due = false, shown = false, released = false;
};
auto handle() -> Handle &;

auto loose() -> Flag;

auto gripped(Whole document) -> PICTURE::Rule;

auto reshaped(const Handle &handle, const PRESS::Pull &pull) -> PICTURE::Rule;

}  // namespace PHOTO::VIEWS::SHAPE
