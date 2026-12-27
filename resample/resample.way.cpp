// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "resample.read.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RESAMPLE;
using PICTURE::SIDE;

void placed(
  const Matrix &back, PICTURE::Cell corner, double half, Places &places) {
  const auto &[a, b, c, d, e, f, g, h, i] = back.rows;
  for (Whole row = 0; row < SIDE; ++row) {
    const double y = (double(corner.y) + double(row) + 0.5) * half;
    for (Whole one = 0; one < SIDE; ++one) {
      const double x = (double(corner.x) + double(one) + 0.5) * half;
      const double depth = g * x + h * y + i;
      const Flag seen = depth > 1e-12;
      const double by = 1 / (seen ? depth : 1);
      const Whole place = row * SIDE + one;
      places.x[place] = seen ? Float((a * x + b * y + c) * by) : BEYOND;
      places.y[place] = seen ? Float((d * x + e * y + f) * by) : BEYOND;
    }
  }
}

}  // namespace

auto PHOTO::RESAMPLE::way(const Matrix &lie) -> Way {
  return
    [back = inverse(lie)](PICTURE::Cell corner, Whole level, Places &places) {
      ::placed(back, corner, double(Whole{1} << level), places);
    };
}
