// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "tools.pose.internal.hpp"

namespace PHOTO::TOOLS::POSE {

struct Sources {
  Vector<PICTURE::Tiles> tiles;
  Vector<PICTURE::Cover> covers;
  PICTURE::Window box;
  Flag edged = false;
};

struct Lay {
  const Held &held;
  const Lie &lie;
  Whole level = 0;
  Map<Whole, Sources> sources;
};

auto begin(const Held &held, const Lie &lie, Whole level) -> Lay;

auto tile(const Lay &lay, Whole layer, Whole tile) -> PICTURE::Tile;

auto shade(const Lay &lay, Whole layer, Whole tile) -> PICTURE::Shade;

struct Task {
  Whole layer = NONE;
  Flag veil = false;
  Whole tile = 0;
};

struct Made {
  PICTURE::Tile tile;
  PICTURE::Shade shade;
};

void put(
  PICTURE::Picture &picture, const Vector<Task> &tasks,
  const Vector<Made> &made);

}  // namespace PHOTO::TOOLS::POSE
