// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../views.hpp"
#include "stroke.hold.hpp"

namespace PHOTO::VIEWS::STROKE {

struct Sample {
  VIEWPORT::Point at;
  Float seconds = 0;
  Flag shift = false;
};

constexpr STRING::Hot NAME = "stroke";

struct Act {
  Whole document = 0, region = 0;
  Way way;
  Flag shift = false, alt = false;
  Flag straight = false;
  Vector<Sample> samples;
  Engine engine;
  Hold hold;
  TOOLS::STROKE::Followed hand;
  VIEWPORT::Point at;
  TOOLS::STROKE::Place last;
  Flag opened = false, begun = false, released = false;
};

auto act() -> Act &;

auto way(STRING::Hot tool) -> const Way *;

auto told() -> Told &;

void laid(Act &now, Float seconds);

void landed(Act &now);

}  // namespace PHOTO::VIEWS::STROKE
