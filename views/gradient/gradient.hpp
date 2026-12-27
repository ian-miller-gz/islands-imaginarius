// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../tools.hpp"
#include "../../views.hpp"

namespace PHOTO::VIEWS::GRADIENT {

struct Act {
  Whole document = 0, region = 0;
  VIEWPORT::Point from, to;
  Ends ends, laid;
  SHEET::Values values;
  PICTURE::Blend blend = PICTURE::NORMAL;
  Whole opacity = 100;
  Flag opened = false, released = false;
  Flag shown = false;
};

auto sheet() -> const SHEET::Sheet &;
auto got() -> SHEET::Values;
void set(const SHEET::Values &values);

auto act() -> Act &;

auto apart(const Act &act) -> Flag;

auto wanted(const Act &act) -> BAKE::Want;

auto drop() -> Flag;

}  // namespace PHOTO::VIEWS::GRADIENT
