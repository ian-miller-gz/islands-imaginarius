// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "resample.matrix.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RESAMPLE;

constexpr double NOTHING = 1e-12;

auto bend(Spot from, Spot to, Spot next) -> double {
  return (to.x - from.x) * (next.y - to.y) - (to.y - from.y) * (next.x - to.x);
}

auto squared(const Corners &to) -> Matrix {
  const auto &[a, b, c, d] = to;
  const double x = a.x - b.x + c.x - d.x, y = a.y - b.y + c.y - d.y;
  const Spot one{b.x - c.x, b.y - c.y}, two{d.x - c.x, d.y - c.y};
  const double area = one.x * two.y - two.x * one.y;
  if (std::abs(area) < ::NOTHING) return {{}};
  const double g = (x * two.y - two.x * y) / area;
  const double h = (one.x * y - x * one.y) / area;
  return {
    {b.x - a.x + g * b.x, d.x - a.x + h * d.x, a.x, b.y - a.y + g * b.y,
     d.y - a.y + h * d.y, a.y, g, h, 1}};
}

}  // namespace

auto PHOTO::RESAMPLE::matrix(const PICTURE::Window &from, const Corners &to)
  -> Matrix {
  const double wide = double(from.to.x - from.from.x);
  const double high = double(from.to.y - from.from.y);
  if (wide <= 0 || high <= 0) return {{}};
  const Spot back{-double(from.from.x), -double(from.from.y)};
  return times(::squared(to), times(scale(1 / wide, 1 / high), shift(back)));
}

auto PHOTO::RESAMPLE::corners(
  const Matrix &matrix, const PICTURE::Window &window) -> Corners {
  const double west = double(window.from.x), north = double(window.from.y);
  const double east = double(window.to.x), south = double(window.to.y);
  return {
    at(matrix, {west, north}), at(matrix, {east, north}),
    at(matrix, {east, south}), at(matrix, {west, south})};
}

auto PHOTO::RESAMPLE::convex(const Corners &corners) -> Flag {
  Whole right = 0, left = 0;
  for (Whole one = 0; one < 4; ++one) {
    const double turned =
      ::bend(corners[one], corners[(one + 1) % 4], corners[(one + 2) % 4]);
    if (turned > ::NOTHING) ++right;
    if (turned < -::NOTHING) ++left;
  }
  return right == 4 || left == 4;
}
