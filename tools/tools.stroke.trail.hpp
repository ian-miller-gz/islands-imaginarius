// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>
#include <cstdint>
#include <memory>

#include "tools.stroke.hpp"

namespace PHOTO::TOOLS::STROKE {

using Depth = std::uint16_t;
using Plane = std::array<Depth, PICTURE::SIDE * PICTURE::SIDE>;

struct Leg {
  Float ax = 0, ay = 0, bx = 0, by = 0;
  Float flow = 1;
  Flag swept = false;
};

struct Ground {
  Plane plane{};
  Vector<Leg> legs;
  Flag whole = false;
};

struct Trail {
  PICTURE::Size size;
  Tip tip;
  Float flow = 1;
  Vector<Place> last;
  Float carried = 0;
  Map<Whole, std::unique_ptr<Ground>> grounds;
  Vector<Whole> stale;
};

auto begin(PICTURE::Size size, const Tip &tip, Float flow) -> Trail;

void reach(Trail &trail, const Place &place);

void cover(Ground &ground, const Tip &tip, PICTURE::Cell corner);

auto shade(const Trail &trail, Whole tile) -> PICTURE::Shade;

auto covered(const Trail &trail) -> PICTURE::Cover;

}  // namespace PHOTO::TOOLS::STROKE
