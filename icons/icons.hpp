// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PHOTO::ICONS {

constexpr Whole SIDE = 16;
constexpr Float WIDTH = 1.5f;

struct Spot {
  Float x = 0, y = 0;
};
using Line = Vector<Spot>;

enum Kind { STROKE, FILL, CUT };

struct Path {
  Kind kind = STROKE;
  Float tone = 1;
  Vector<Line> lines;
};

auto read(const String &paths) -> Vector<Path>;

auto drawn(const String &paths, Whole side) -> Vector<Byte>;

}  // namespace PHOTO::ICONS
