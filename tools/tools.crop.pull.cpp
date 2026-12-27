// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <numbers>

#include "tools.crop.hpp"

using namespace PHOTO;

namespace {
using namespace PHOTO::TOOLS;
using CROP::Crop, PICTURE::Spot;

constexpr double DEGREES = 180 / std::numbers::pi, CIRCLE = 360, STEP = 15;

constexpr Spot SIDES[] = {{-1, -1}, {0, -1}, {1, -1}, {1, 0},
                          {1, 1},   {0, 1},  {-1, 1}, {-1, 0}};

auto turned(const Crop &start, Spot from, Spot to, Flag stepped) -> Crop {
  const Spot &middle = start.middle;
  const double then = std::atan2(from.y - middle.y, from.x - middle.x);
  const double now = std::atan2(to.y - middle.y, to.x - middle.x);
  double angle =
    start.angle + std::remainder((now - then) * ::DEGREES, ::CIRCLE);
  if (stepped) angle = std::round(angle / ::STEP) * ::STEP;
  Crop made = start;
  made.angle = std::clamp(angle, -CROP::STEEP, CROP::STEEP);
  return made;
}

auto moved(const Crop &start, Spot by, Flag straight) -> Crop {
  if (straight) (std::abs(by.x) < std::abs(by.y) ? by.x : by.y) = 0;
  Crop made = start;
  made.middle.x += by.x;
  made.middle.y += by.y;
  return made;
}

void shaped(Crop &made, Spot side, double ratio) {
  const double down = made.h * ratio;
  if (side.x == 0)
    made.w = down;
  else if (side.y != 0)
    made.w = std::max(made.w, down);
  made.w = std::max({made.w, ratio, 1.0});
  made.h = made.w / ratio;
}

}  // namespace

auto PHOTO::TOOLS::CROP::pulled(
  const Crop &start, HANDLES::Part part, Spot from, Spot to, double ratio,
  const HANDLES::Chord &chord) -> Crop {
  const Spot by{to.x - from.x, to.y - from.y};
  if (part == HANDLES::OUTSIDE) return ::turned(start, from, to, chord.shift);
  if (part > HANDLES::WEST) return ::moved(start, by, chord.shift);
  const Spot side = ::SIDES[part];
  const Spot along = RESAMPLE::at(RESAMPLE::turn(-start.angle), by);
  const double times = chord.alt ? 2 : 1;
  Crop made = start;
  made.w = std::max(start.w + side.x * along.x * times, 1.0);
  made.h = std::max(start.h + side.y * along.y * times, 1.0);
  if (chord.shift && ratio <= 0) ratio = start.w / start.h;
  if (ratio > 0) ::shaped(made, side, ratio);
  if (chord.alt) return made;
  const Spot shift = RESAMPLE::at(
    RESAMPLE::turn(start.angle),
    {side.x * (made.w - start.w) / 2, side.y * (made.h - start.h) / 2});
  made.middle = {start.middle.x + shift.x, start.middle.y + shift.y};
  return made;
}

auto PHOTO::TOOLS::CROP::drawn(Spot from, Spot to, double ratio) -> Crop {
  double w = std::max(std::abs(to.x - from.x), 1.0);
  double h = std::max(std::abs(to.y - from.y), 1.0);
  if (ratio > 0) {
    w = std::max({w, h * ratio, ratio});
    h = w / ratio;
  }
  const double x = to.x < from.x ? -w : w, y = to.y < from.y ? -h : h;
  return {{from.x + x / 2, from.y + y / 2}, w, h, 0};
}
