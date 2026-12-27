// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "tools.pose.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto around(const Corners &corners) -> Window {
  const auto [west, east] = std::ranges::minmax(corners, {}, &Spot::x);
  const auto [north, south] = std::ranges::minmax(corners, {}, &Spot::y);
  const auto held = [](double value) {
    return Integer(std::clamp(value, -1e6, 1e6));
  };
  return {
    {held(std::floor(west.x)) - 1, held(std::floor(north.y)) - 1},
    {held(std::ceil(east.x)) + 1, held(std::ceil(south.y)) + 1}};
}

auto still(const Matrix &lie) -> Flag {
  return RESAMPLE::exact(lie) && lie.rows[0] / lie.rows[8] > 0.5 &&
         lie.rows[4] / lie.rows[8] > 0.5;
}

}  // namespace

auto PHOTO::TOOLS::POSE::moved(const Held &held, Cell by) -> Lie {
  const auto &[from, to] = held.box;
  Lie lie;
  lie.by = by;
  lie.lie = RESAMPLE::shift({double(by.x), double(by.y)});
  lie.within = {{from.x + by.x, from.y + by.y}, {to.x + by.x, to.y + by.y}};
  return lie;
}

auto PHOTO::TOOLS::POSE::lie(
  const Held &held, const Matrix &lie, Reading reading) -> Lie {
  if (::still(lie))
    return moved(
      held, {Integer(std::lround(lie.rows[2] / lie.rows[8])),
             Integer(std::lround(lie.rows[5] / lie.rows[8]))});
  const Spot from{double(held.from.x), double(held.from.y)};
  return {
    RESAMPLE::way(RESAMPLE::times(lie, RESAMPLE::shift(from))), reading,
    std::nullopt, ::around(RESAMPLE::corners(lie, held.box)), lie};
}
