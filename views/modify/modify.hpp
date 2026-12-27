// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../tools.hpp"
#include "../../views.hpp"
#include "../../work.hpp"

namespace PHOTO::VIEWS::MODIFY {

namespace EDGE = TOOLS::MODIFY;

struct Trial {
  Whole document = 0;
  EDGE::Act act = EDGE::FEATHER;
  STRING::Hot name = "";
  PICTURE::Selection before;
  Float asked = 0, made = 0;
  std::shared_ptr<const PICTURE::Cover> after;
  Flag bare = false;
  Whole number = 0;
  Flag shows = false, works = false, lands = false;
};

auto trial() -> Trial &;

auto job(const Trial &now) -> WORK::Job;

auto begin(EDGE::Act act, STRING::Hot name) -> Flag;

void show(Float number);
void rest();

void land(Float number);

auto drop() -> Flag;

}  // namespace PHOTO::VIEWS::MODIFY
