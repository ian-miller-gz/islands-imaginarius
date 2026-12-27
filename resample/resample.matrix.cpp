// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <numbers>
#include <utility>

#include "resample.matrix.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RESAMPLE;

constexpr double FAR = -1e9, NEAR = 1e-6, NOTHING = 1e-300;

auto whole(double value) -> Flag {
  return std::abs(value - std::round(value)) < ::NEAR;
}

auto picks(double x, double y) -> Flag {
  return ::whole(x) && ::whole(y) &&
         std::abs(std::abs(x) + std::abs(y) - 1) < ::NEAR;
}

}  // namespace

auto PHOTO::RESAMPLE::times(const Matrix &second, const Matrix &first)
  -> Matrix {
  Matrix made;
  for (Whole row = 0; row < 3; ++row)
    for (Whole one = 0; one < 3; ++one) {
      double &sum = made.rows[row * 3 + one] = 0;
      for (Whole by = 0; by < 3; ++by)
        sum += second.rows[row * 3 + by] * first.rows[by * 3 + one];
    }
  return made;
}

auto PHOTO::RESAMPLE::inverse(const Matrix &matrix) -> Matrix {
  const auto &[a, b, c, d, e, f, g, h, i] = matrix.rows;
  const double whole =
    a * (e * i - f * h) - b * (d * i - f * g) + c * (d * h - e * g);
  if (std::abs(whole) < ::NOTHING) return {{}};
  Matrix made{
    {e * i - f * h, c * h - b * i, b * f - c * e, f * g - d * i, a * i - c * g,
     c * d - a * f, d * h - e * g, b * g - a * h, a * e - b * d}};
  for (double &one : made.rows) one /= whole;
  return made;
}

auto PHOTO::RESAMPLE::shift(Spot by) -> Matrix {
  return {{1, 0, by.x, 0, 1, by.y, 0, 0, 1}};
}

auto PHOTO::RESAMPLE::scale(double x, double y) -> Matrix {
  return {{x, 0, 0, 0, y, 0, 0, 0, 1}};
}

auto PHOTO::RESAMPLE::turn(double degrees) -> Matrix {
  const double quarters = std::round(degrees / 90);
  const double angle = (degrees - quarters * 90) * std::numbers::pi / 180;
  double x = std::cos(angle), y = std::sin(angle);
  for (Integer left = (Integer(quarters) % 4 + 4) % 4; left > 0; --left)
    x = -std::exchange(y, x);
  return {{x, -y, 0, y, x, 0, 0, 0, 1}};
}

auto PHOTO::RESAMPLE::about(const Matrix &matrix, Spot middle) -> Matrix {
  return times(shift(middle), times(matrix, shift({-middle.x, -middle.y})));
}

auto PHOTO::RESAMPLE::at(const Matrix &matrix, Spot spot) -> Spot {
  const auto &[a, b, c, d, e, f, g, h, i] = matrix.rows;
  const double depth = g * spot.x + h * spot.y + i;
  if (!(depth > ::NOTHING)) return {::FAR, ::FAR};
  return {
    (a * spot.x + b * spot.y + c) / depth,
    (d * spot.x + e * spot.y + f) / depth};
}

auto PHOTO::RESAMPLE::exact(const Matrix &matrix) -> Flag {
  const auto &[a, b, c, d, e, f, g, h, i] = matrix.rows;
  if (std::abs(i) < ::NOTHING) return false;
  constexpr double SMALL = ::NEAR / PICTURE::MOST;
  return std::abs(g / i) < SMALL && std::abs(h / i) < SMALL &&
         ::picks(a / i, b / i) && ::picks(d / i, e / i) &&
         std::abs(std::abs(a * e - b * d) / (i * i) - 1) < ::NEAR &&
         ::whole(c / i) && ::whole(f / i);
}
