// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../session.hpp"
#include "../../views.hpp"

namespace PHOTO::VIEWS::CROP {

using PICTURE::Spot;

struct Shape {
  Whole ratio = 0;
  Flag swapped = false;
  auto operator==(const Shape &) const -> Flag = default;
};

struct Stand {
  Crop crop;
  Shape shape;
  Spot seat;
  auto operator==(const Stand &) const -> Flag = default;
};

struct Act {
  Whole document = 0;
  PICTURE::Size size;
  Stand start, now;
  Flag fitted = false;
  Flag pulled = false;
  Flag numbered = false;
  Flag ruled = false;
  Spot from, to;
  Vector<Stand> past, future;
};

auto act() -> Act &;

struct Choice {
  Shape shape;
  Whole lines = 0;
};

auto choice() -> Choice &;

auto free() -> Flag;

void turn();

void change(const Stand &stand);

auto followed(const Stand &stand, const Crop &crop) -> Stand;

auto lie(const Stand &stand) -> TOOLS::CROP::Lie;

auto seen(const Stand &stand) -> Crop;

auto ratio(const Shape &shape, PICTURE::Size size) -> double;

auto ratios() -> Vector<STRING::Hot>;

void swap();

void dress();

void show();

auto grip(Whole region, VIEWPORT::Point at) -> TOOLS::HANDLES::Part;

auto draws() -> Flag;

}  // namespace PHOTO::VIEWS::CROP
