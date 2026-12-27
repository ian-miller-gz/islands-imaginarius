// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "tools.handles.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::HANDLES;

auto moved(const Pull &pull) -> Box {
  Spot by = pull.by;
  if (pull.chord.shift) (std::abs(by.x) < std::abs(by.y) ? by.x : by.y) = 0;
  if (pull.part != MIDDLE) return laid(pull.start, RESAMPLE::shift(by));
  Box box = pull.start;
  box.middle = {box.middle.x + by.x, box.middle.y + by.y};
  return box;
}

auto chorded(Part part, Mode mode, const Chord &chord) -> Mode {
  if (mode != FREE) return mode;
  if (!chord.control) return SCALE;
  if (cornered(part)) return chord.shift && chord.alt ? PERSPECTIVE : DISTORT;
  return chord.shift ? SKEW : DISTORT;
}

auto pulled(const Pull &pull, Mode mode, Spot from) -> Box {
  if (pull.part == INSIDE || pull.part == MIDDLE) return ::moved(pull);
  if (mode == ROTATE || (mode == FREE && pull.part == OUTSIDE))
    return turned(pull, from);
  if (pull.part == OUTSIDE) return pull.start;
  switch (::chorded(pull.part, mode, pull.chord)) {
    case SKEW:
      return skewed(pull);
    case DISTORT:
      return distorted(pull);
    case PERSPECTIVE:
      return cornered(pull.part) ? receding(pull) : skewed(pull);
    default:
      return scaled(pull);
  }
}

}  // namespace

auto PHOTO::TOOLS::HANDLES::box(const PICTURE::Window &window) -> Box {
  const double west = double(window.from.x), east = double(window.to.x);
  const double north = double(window.from.y), south = double(window.to.y);
  return {
    {{{west, north}, {east, north}, {east, south}, {west, south}}},
    {(west + east) / 2, (north + south) / 2}};
}

auto PHOTO::TOOLS::HANDLES::handle(const Corners &corners, Part part) -> Spot {
  const Spot &one = corners[part / 2 % 4];
  if (cornered(part)) return one;
  const Spot &other = corners[(part / 2 + 1) % 4];
  return {(one.x + other.x) / 2, (one.y + other.y) / 2};
}

auto PHOTO::TOOLS::HANDLES::laid(const Box &box, const RESAMPLE::Matrix &matrix)
  -> Box {
  Box made = box;
  for (Spot &corner : made.corners) corner = RESAMPLE::at(matrix, corner);
  made.middle = RESAMPLE::at(matrix, box.middle);
  return made;
}

auto PHOTO::TOOLS::HANDLES::pulled(
  const Box &start, Part part, Mode mode, Spot from, Spot to,
  const Chord &chord) -> Box {
  const Box made =
    ::pulled({start, part, {to.x - from.x, to.y - from.y}, chord}, mode, from);
  return RESAMPLE::convex(made.corners) ? made : start;
}
