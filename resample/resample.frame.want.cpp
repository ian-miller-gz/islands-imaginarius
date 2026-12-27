// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "resample.frame.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RESAMPLE;

constexpr double NEAR = 1e-6;

auto middle(PICTURE::Size size) -> Spot {
  return {double(size.w) / 2, double(size.h) / 2};
}

auto side(double length) -> Whole {
  return Whole(std::max(1.0, std::ceil(length - ::NEAR)));
}

}  // namespace

auto PHOTO::RESAMPLE::FRAMES::scaled(PICTURE::Size from, PICTURE::Size to)
  -> Matrix {
  return scale(double(to.w) / double(from.w), double(to.h) / double(from.h));
}

auto PHOTO::RESAMPLE::FRAMES::turned(PICTURE::Size from, double degrees)
  -> Want {
  const Matrix turn = RESAMPLE::turn(degrees);
  const double x = std::abs(turn.rows[0]), y = std::abs(turn.rows[3]);
  const double w = double(from.w), h = double(from.h);
  const PICTURE::Size size{::side(w * x + h * y), ::side(w * y + h * x)};
  const Spot old = ::middle(from);
  const Matrix lie =
    times(shift(::middle(size)), times(turn, shift({-old.x, -old.y})));
  return {size, lie};
}

auto PHOTO::RESAMPLE::FRAMES::flipped(PICTURE::Size from, Flag down) -> Want {
  const Matrix turn = down ? scale(1, -1) : scale(-1, 1);
  return {from, about(turn, ::middle(from))};
}

auto PHOTO::RESAMPLE::FRAMES::parts(
  const PICTURE::Picture &picture, const Want &want) -> Whole {
  Whole planes = picture.selection && picture.selection->table ? 1 : 0;
  for (const PICTURE::Layer &layer : picture.layers) {
    if (layer.tiles.table) ++planes;
    if (layer.mask && layer.mask->table) ++planes;
  }
  for (const PICTURE::Saved &saved : picture.saved)
    if (saved.mask && saved.mask->table) ++planes;
  return planes * PICTURE::tiles(want.size);
}
