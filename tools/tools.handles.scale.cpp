// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <numbers>

#include "tools.handles.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::HANDLES;

constexpr double NEAR = 1e-9, STEP = 15, DEGREES = 180 / std::numbers::pi;

auto less(Spot one, Spot other) -> Spot {
  return {one.x - other.x, one.y - other.y};
}

auto fixed(const Pull &pull) -> Spot {
  const Part other = Part((pull.part + 4) % 8);
  return pull.chord.alt ? pull.start.middle : handle(pull.start.corners, other);
}

auto axes(const Corners &corners) -> RESAMPLE::Matrix {
  const Spot across = ::less(corners[1], corners[0]);
  const Spot down = ::less(corners[3], corners[0]);
  return {{across.x, down.x, 0, across.y, down.y, 0, 0, 0, 1}};
}

auto times(double now, double then) -> double {
  return std::abs(then) < ::NEAR ? 1 : now / then;
}

}  // namespace

auto PHOTO::TOOLS::HANDLES::scaled(const Pull &pull) -> Box {
  const Spot fixed = ::fixed(pull);
  const Spot then = ::less(handle(pull.start.corners, pull.part), fixed);
  const Spot now{then.x + pull.by.x, then.y + pull.by.y};
  if (cornered(pull.part) && !pull.chord.shift) {
    const double by = ::times(
      now.x * then.x + now.y * then.y, then.x * then.x + then.y * then.y);
    return laid(pull.start, RESAMPLE::about(RESAMPLE::scale(by, by), fixed));
  }
  const RESAMPLE::Matrix axes = ::axes(pull.start.corners);
  const RESAMPLE::Matrix back = RESAMPLE::inverse(axes);
  const Spot from = RESAMPLE::at(back, then), to = RESAMPLE::at(back, now);
  const Flag upright = pull.part == NORTH || pull.part == SOUTH;
  const Flag level = pull.part == EAST || pull.part == WEST;
  const RESAMPLE::Matrix scale = RESAMPLE::scale(
    upright ? 1 : ::times(to.x, from.x), level ? 1 : ::times(to.y, from.y));
  return laid(
    pull.start, RESAMPLE::about(
                  RESAMPLE::times(axes, RESAMPLE::times(scale, back)), fixed));
}

auto PHOTO::TOOLS::HANDLES::turned(const Pull &pull, Spot from) -> Box {
  const Spot arm = ::less(from, pull.start.middle);
  const double then = std::atan2(arm.y, arm.x);
  const double now = std::atan2(arm.y + pull.by.y, arm.x + pull.by.x);
  double angle = (now - then) * ::DEGREES;
  if (pull.chord.shift) {
    const Spot side = ::less(pull.start.corners[1], pull.start.corners[0]);
    const double stood = std::atan2(side.y, side.x) * ::DEGREES;
    angle = std::round((stood + angle) / ::STEP) * ::STEP - stood;
  }
  return laid(
    pull.start, RESAMPLE::about(RESAMPLE::turn(angle), pull.start.middle));
}
