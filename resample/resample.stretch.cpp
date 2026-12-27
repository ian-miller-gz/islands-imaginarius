// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "resample.stretch.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RESAMPLE;
using PICTURE::SIDE;

struct Axis {
  std::array<Taps, SIDE> taps;
  Whole count = SIDE;
  Vector<Float> weights;
  Whole room = 0;
};

auto axis(Integer corner, Whole side, double step, Reading reading) -> Axis {
  const double width = std::max(step, 1.0);
  Axis made;
  made.count = std::min(SIDE, side - Whole(corner));
  made.room = Whole(width * 4) + 3;
  made.weights.resize(made.room * SIDE);
  for (Whole one = 0; one < made.count; ++one)
    made.taps[one] = weigh(
      reading, (double(corner) + double(one) + 0.5) * step - 0.5, width,
      made.weights.data() + one * made.room);
  return made;
}

auto window(const Axis &across, const Axis &down) -> PICTURE::Window {
  const auto past = [](const Taps &taps) {
    return taps.first + Integer(taps.count);
  };
  return {
    {across.taps.front().first, down.taps.front().first},
    {past(across.taps[across.count - 1]), past(down.taps[down.count - 1])}};
}

auto across(const Block &block, const Axis &axis) -> Vector<Dot> {
  const Integer north = block.window.from.y;
  const Whole high = Whole(block.window.to.y - north);
  Vector<Dot> made(high * SIDE);
  for (Whole y = 0; y < high; ++y)
    for (Whole x = 0; x < axis.count; ++x) {
      const Dot *from = block.at(axis.taps[x].first, north + Integer(y));
      const Float *by = axis.weights.data() + x * axis.room;
      Dot sum{};
      for (Whole one = 0; one < axis.taps[x].count; ++one)
        sum += from[one] * by[one];
      made[y * SIDE + x] = sum;
    }
  return made;
}

void down(
  const Vector<Dot> &rows, Integer north, const Axis &axis, Dots &made) {
  made.fill(Dot{});
  for (Whole y = 0; y < axis.count; ++y) {
    std::array<Dot, SIDE> sums{};
    const Dot *from = rows.data() + Whole(axis.taps[y].first - north) * SIDE;
    for (Whole one = 0; one < axis.taps[y].count; ++one, from += SIDE)
      for (Whole x = 0; x < SIDE; ++x)
        sums[x] += from[x] * axis.weights[y * axis.room + one];
    for (Whole x = 0; x < SIDE; ++x) made[y * SIDE + x] = held(sums[x]);
  }
}

}  // namespace

auto PHOTO::RESAMPLE::stretched(
  Block &block, const Stretch &stretch, Whole tile, Dots &made,
  const Gather &gather) -> Flag {
  const PICTURE::Cell at = PICTURE::corner(stretch.to, tile);
  const Axis right =
    ::axis(at.x, stretch.to.w, stretch.across, stretch.reading);
  const Axis below = ::axis(at.y, stretch.to.h, stretch.down, stretch.reading);
  if (!gather(block, ::window(right, below))) return false;
  ::down(::across(block, right), block.window.from.y, below, made);
  return true;
}
