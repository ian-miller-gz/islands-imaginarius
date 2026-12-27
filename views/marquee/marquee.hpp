// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>

#include "../../tools.hpp"
#include "../../views.hpp"

namespace PHOTO::VIEWS::MARQUEE {

namespace SELECT = TOOLS::SELECT;

constexpr STRING::Hot BOX = "marquee", ELLIPSE = "elliptical", LASSO = "lasso";

struct Choice {
  SELECT::Rule rule;
  Flag smooth = true;
  Float feather = 0.0f;
  std::array<SELECT::Rule, 3> rests = {
    {{.style = SELECT::NORMAL},
     {.style = SELECT::RATIO},
     {.style = SELECT::FIXED, .wide = 64, .high = 64}}};
};

struct Making {
  SELECT::Figure figure;
  PICTURE::Size size;
  PICTURE::Selection made;
};
using Work = std::shared_ptr<Making>;

struct Act {
  Whole document = 0;
  STRING::Hot tool = "";
  Choice choice;
  SELECT::Join join = SELECT::NEW;
  INPUT::Chord spent;
  PICTURE::Cell from, to;
  PICTURE::Cell by;
  SELECT::Path path;
  Flag landed = false;
  Flag opened = false, dragged = false, released = false;
  Flag stale = true;
  Work work;
  PICTURE::Selection made;
};

auto act() -> Act &;
auto size() -> PICTURE::Size;
void carried(Act &now, PICTURE::Cell last);

void chorded(Act &now, const INPUT::Chord &held);
void lined(Act &now, const PRESS::Pull &pull);

auto drop() -> Flag;

void begin(const PRESS::Pull &pull);

void still(const PRESS::Pull &pull);

auto hand() -> STRING::Hot;

auto choice(STRING::Hot tool) -> Choice &;

auto boxed(STRING::Hot tool) -> Flag;

auto meant(const Act &act) -> Flag;

auto extent(const Act &act) -> SELECT::Box;

auto figure(const Act &act) -> SELECT::Figure;

void make(Act &act);

auto sheet(STRING::Hot tool) -> const SHEET::Sheet &;

auto got(STRING::Hot tool) -> SHEET::Values;
void set(STRING::Hot tool, const SHEET::Values &values);

}  // namespace PHOTO::VIEWS::MARQUEE
