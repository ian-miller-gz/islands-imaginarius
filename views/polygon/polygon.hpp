// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <memory>

#include "../../tools.hpp"
#include "../../views.hpp"

namespace PHOTO::VIEWS::POLYGON {

namespace SELECT = TOOLS::SELECT;

constexpr STRING::Hot NAME = "polygonal";
constexpr Whole LEAST = 3;

struct Choice {
  Flag smooth = true;
  Float feather = 0.0f;
};

struct Making {
  TOOLS::SELECT::Figure figure;
  PICTURE::Size size;
  PICTURE::Selection made;
};
using Work = std::shared_ptr<Making>;

struct Act {
  Whole document = 0;
  SELECT::Join join = SELECT::NEW;
  Vector<PICTURE::Spot> corners;
  Vector<PICTURE::Spot> spare;
  PICTURE::Spot hand;
  Float last = 0.0f;
  Flag closed = false;
  Work work;
  PICTURE::Selection made;
};

auto act() -> Act &;

auto drop() -> Flag;

void close();

void press(const PRESS::Pull &pull);

auto back() -> Flag;

auto again() -> Flag;

void make(Act &act);

auto choice() -> Choice &;

auto sheet() -> const SHEET::Sheet &;

auto got() -> SHEET::Values;

void set(const SHEET::Values &values);

auto closes(Whole region, PICTURE::Spot at) -> Flag;

auto beside(Whole region, PICTURE::Spot at, PICTURE::Spot corner, double units)
  -> Flag;

}  // namespace PHOTO::VIEWS::POLYGON
