// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "tools.handles.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::HANDLES;

constexpr double NEAR = 1e-6, HALF = 180, QUARTER = 90;

auto whole(double value) -> Flag {
  return std::abs(value - std::round(value)) < ::NEAR;
}

auto even(const Corners &corners) -> Flag {
  const auto &[one, two, three, four] = corners;
  const double x = two.x - one.x, y = two.y - one.y;
  const double u = four.x - one.x, v = four.y - one.y;
  const Flag level = std::abs(y) < ::NEAR && std::abs(u) < ::NEAR;
  const Flag upright = std::abs(x) < ::NEAR && std::abs(v) < ::NEAR;
  return (level || upright) && ::whole(x + y) && ::whole(u + v);
}

auto seated(const Box &box) -> Box {
  if (!::even(box.corners)) return box;
  const auto &[one, two, three, four] = box.corners;
  const Flag wide = std::abs(three.x - one.x) > std::abs(three.y - one.y);
  const double lean = wide ? ::NEAR : -::NEAR;
  return laid(
    box,
    RESAMPLE::shift(
      {std::round(one.x + lean) - one.x, std::round(one.y + lean) - one.y}));
}

auto lie(const Box &box, PICTURE::Size taken) -> RESAMPLE::Matrix {
  return RESAMPLE::matrix(PICTURE::window(taken), box.corners);
}

}  // namespace

auto PHOTO::TOOLS::HANDLES::about(
  const Box &box, const RESAMPLE::Matrix &matrix) -> Box {
  const Box made = laid(box, RESAMPLE::about(matrix, box.middle));
  return RESAMPLE::convex(made.corners) ? ::seated(made) : box;
}

auto PHOTO::TOOLS::HANDLES::told(const Box &box, PICTURE::Size taken)
  -> std::optional<Numbers> {
  std::optional<Numbers> told = numbers(box, taken);
  if (!told) return told;
  told->x = box.middle.x;
  told->y = box.middle.y;
  if (told->h > 0 || std::abs(told->angle) <= ::QUARTER) return told;
  told->w = -told->w;
  told->h = -told->h;
  told->angle += told->angle > 0 ? -::HALF : ::HALF;
  return told;
}

auto PHOTO::TOOLS::HANDLES::typed(
  const Box &box, const Numbers &numbers, PICTURE::Size taken) -> Box {
  const Box made = boxed(numbers, taken);
  if (!RESAMPLE::convex(made.corners)) return box;
  const Spot heart =
    RESAMPLE::at(RESAMPLE::inverse(::lie(box, taken)), box.middle);
  const Spot now = RESAMPLE::at(::lie(made, taken), heart);
  const Spot by{numbers.x - now.x, numbers.y - now.y};
  return {laid(made, RESAMPLE::shift(by)).corners, {numbers.x, numbers.y}};
}
