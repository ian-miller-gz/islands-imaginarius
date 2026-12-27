// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <optional>

#include "../resample.hpp"

namespace PHOTO::TOOLS::HANDLES {

using RESAMPLE::Corners, RESAMPLE::Spot;

enum Part {
  NORTHWEST,
  NORTH,
  NORTHEAST,
  EAST,
  SOUTHEAST,
  SOUTH,
  SOUTHWEST,
  WEST,
  INSIDE,
  OUTSIDE,
  MIDDLE
};

enum Mode { FREE, SCALE, ROTATE, SKEW, DISTORT, PERSPECTIVE };

struct Chord {
  Flag control = false, shift = false, alt = false;
};

struct Box {
  Corners corners;
  Spot middle;
};

struct Numbers {
  double x = 0, y = 0;
  double w = 100, h = 100;
  double angle = 0;
  double skew = 0;
};

auto box(const PICTURE::Window &window) -> Box;

auto grip(const Box &box, Spot at, double unit) -> Part;

auto pulled(
  const Box &start, Part part, Mode mode, Spot from, Spot to,
  const Chord &chord) -> Box;

auto numbers(const Box &box, PICTURE::Size taken) -> std::optional<Numbers>;

auto boxed(const Numbers &numbers, PICTURE::Size taken) -> Box;

auto told(const Box &box, PICTURE::Size taken) -> std::optional<Numbers>;

auto typed(const Box &box, const Numbers &numbers, PICTURE::Size taken) -> Box;

auto about(const Box &box, const RESAMPLE::Matrix &matrix) -> Box;

}  // namespace PHOTO::TOOLS::HANDLES
