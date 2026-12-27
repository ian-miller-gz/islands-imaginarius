// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "recipe.mosaic.hpp"

namespace {
using namespace PHOTO;
using RECIPE::MOSAIC::Axis;
using RECIPE::MOSAIC::Run;

auto cell(const Axis &axis, Integer pixel) -> Integer {
  return Integer(std::floor((double(pixel) + 0.5 - axis.from) / axis.side));
}

auto run(const Axis &axis, Integer cell, double step) -> Run {
  const double start = axis.from + double(cell) * axis.side;
  const double low = std::clamp(start, 0.0, axis.most);
  const double high = std::clamp(start + axis.side, 0.0, axis.most);
  Run made{Integer(std::floor(low / step)), {}};
  for (Integer at = made.first; low < high && double(at) * step < high; ++at) {
    const double west = std::max(low, double(at) * step);
    const double east = std::min(high, double(at + 1) * step);
    made.parts.push_back(Float((east - west) / (high - low)));
  }
  return made;
}

}  // namespace

auto PHOTO::RECIPE::MOSAIC::line(
  const Axis &axis, Integer from, Integer to, double step) -> Line {
  Line made{::cell(axis, from), 0, 0, {}, {}};
  for (Integer at = from; at < to; ++at)
    made.places.push_back(Whole(::cell(axis, at) - made.first));
  if (made.places.empty()) return made;
  for (Whole one = 0; one <= made.places.back(); ++one)
    made.runs.push_back(::run(axis, made.first + Integer(one), step));
  made.from = made.runs.front().first;
  for (const Run &one : made.runs)
    made.to = std::max(made.to, one.first + Integer(one.parts.size()));
  return made;
}
