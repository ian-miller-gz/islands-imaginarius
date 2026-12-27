// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../tools.hpp"
#include "../../views.hpp"
#include "../../work.hpp"

namespace PHOTO::VIEWS::GROWING {

namespace GROWN = TOOLS::QUICK;
namespace SELECT = TOOLS::SELECT;

constexpr STRING::Hot NAME = "quick";

struct Made {
  PICTURE::Selection own, all;
};

struct Act {
  Whole document = 0;
  SELECT::Join join = SELECT::NEW;
  GROWN::Stroke stroke;
  Flag shown = false;
  Flag begun = false;
  std::shared_ptr<const COMPOSITE::Levels> levels;
  Made made;
  Whole number = 0;
  Flag works = false, closed = false;
};

auto act() -> Act &;

auto next() -> Act &;

auto held() -> Act &;

auto sheet() -> const SHEET::Sheet &;

void begin(const PRESS::Pull &pull);

void reach(VIEWPORT::Point at);

auto drop() -> Flag;

auto ask() -> Flag;

}  // namespace PHOTO::VIEWS::GROWING
