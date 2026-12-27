// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <numbers>

#include "tools.handles.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::HANDLES;

constexpr double DEGREES = 180 / std::numbers::pi, NEAR = 1e-6;

struct Axes {
  double a = 1, b = 0, d = 0, e = 1;
};

auto axes(const Corners &corners, PICTURE::Size taken) -> Axes {
  const auto &[one, two, three, four] = corners;
  const double w = double(taken.w), h = double(taken.h);
  return {
    (two.x - one.x) / w, (four.x - one.x) / h, (two.y - one.y) / w,
    (four.y - one.y) / h};
}

auto even(const Corners &corners) -> Flag {
  const auto &[one, two, three, four] = corners;
  const double across = std::hypot(three.x - one.x, three.y - one.y) +
                        std::hypot(four.x - two.x, four.y - two.y);
  return std::hypot(
           one.x + three.x - two.x - four.x,
           one.y + three.y - two.y - four.y) <= ::NEAR * across;
}

}  // namespace

auto PHOTO::TOOLS::HANDLES::numbers(const Box &box, PICTURE::Size taken)
  -> std::optional<Numbers> {
  if (taken.w == 0 || taken.h == 0 || !::even(box.corners)) return {};
  const auto [a, b, d, e] = ::axes(box.corners, taken);
  const double area = a * e - b * d, w = std::hypot(a, d);
  if (std::abs(area) < ::NEAR * ::NEAR) return {};
  const auto &[one, two, three, four] = box.corners;
  return Numbers{
    (one.x + three.x) / 2,
    (one.y + three.y) / 2,
    100 * w,
    100 * area / w,
    std::atan2(d, a) * ::DEGREES,
    std::atan((a * b + d * e) / area) * ::DEGREES};
}

auto PHOTO::TOOLS::HANDLES::boxed(const Numbers &numbers, PICTURE::Size taken)
  -> Box {
  const Spot middle{numbers.x, numbers.y};
  const double lean = std::tan(numbers.skew / ::DEGREES);
  const RESAMPLE::Matrix lie = RESAMPLE::times(
    RESAMPLE::times(RESAMPLE::shift(middle), RESAMPLE::turn(numbers.angle)),
    RESAMPLE::times(
      RESAMPLE::Matrix{{1, lean, 0, 0, 1, 0, 0, 0, 1}},
      RESAMPLE::scale(numbers.w / 100, numbers.h / 100)));
  const double x = double(taken.w) / 2, y = double(taken.h) / 2;
  Box made{{{{-x, -y}, {x, -y}, {x, y}, {-x, y}}}, middle};
  for (Spot &corner : made.corners) corner = RESAMPLE::at(lie, corner);
  return made;
}
