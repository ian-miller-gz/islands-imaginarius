// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "tools.quick.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::QUICK;

constexpr Float DARK = 30;
constexpr Float DIM = 40;
constexpr Float FINE = 64, STEP = 3;

auto seat(Float part) -> Whole {
  return Whole(std::clamp(part, 0.0f, 1.0f) * Float(BINS - 1) + 0.5f);
}

auto rough(const Field &field, Whole at) -> Float {
  const Whole x = at % field.wide, y = at / field.wide;
  int sum = 0;
  if (x + 1 < field.wide)
    sum += apart(field.colours[at], field.colours[at + 1]);
  if (y + 1 < field.high)
    sum += apart(field.colours[at], field.colours[at + field.wide]);
  const PICTURE::Colour calm = field.calm[at];
  const int light = (calm.red + calm.green + calm.blue) / 3;
  return Float(sum) / (Float(light) + ::DARK);
}

}  // namespace

auto PHOTO::TOOLS::QUICK::hued(PICTURE::Colour one) -> Whole {
  if (one.alpha < 128) return CLEAR;
  const Float red = one.red, green = one.green, blue = one.blue;
  const Float sum = red + green + blue;
  const Float warm = (red - green) / (sum + ::DIM) * 1.5f + 0.5f;
  const Float cold = (green - blue) / (sum + ::DIM) + 0.5f;
  const Whole light = ::seat(std::sqrt(sum / Float(3 * PALETTE::WHOLE)));
  return (light * BINS + ::seat(warm)) * BINS + ::seat(cold);
}

void PHOTO::TOOLS::QUICK::evened(Vector<Float> &row, Whole step) {
  const Vector<Float> before = row;
  for (Whole at = step; at + step < row.size(); ++at)
    row[at] = (before[at - step] + before[at] + before[at + step]) / 3;
}

auto PHOTO::TOOLS::QUICK::grained(const Field &field) -> Vector<Byte> {
  Vector<Float> grain(field.colours.size());
  for (Whole at = 0; at < grain.size(); ++at) grain[at] = ::rough(field, at);
  for (const Whole step : {Whole{1}, Whole{1}, field.wide, field.wide})
    evened(grain, step);
  Vector<Byte> grades(grain.size());
  for (Whole at = 0; at < grain.size(); ++at)
    grades[at] = Byte(
      std::min(std::log2(grain[at] * ::FINE + 1) * ::STEP, Float(GRADES - 1)));
  return grades;
}

void PHOTO::TOOLS::QUICK::broaden(Field &field) {
  const Integer reach = std::max<Integer>(Integer(field.tip / 2), 1);
  Vector<Float> sums;
  field.broad = field.likes;
  const auto mean = [&](Whole start, Whole step, Whole count) {
    sums.assign(count + 1, 0);
    for (Whole one = 0; one < count; ++one)
      sums[one + 1] = sums[one] + field.broad[start + one * step];
    for (Integer one = 0; one < Integer(count); ++one) {
      const Integer from = std::max<Integer>(one - reach, 0);
      const Integer to = std::min<Integer>(one + reach + 1, Integer(count));
      field.broad[start + Whole(one) * step] =
        (sums[Whole(to)] - sums[Whole(from)]) / Float(to - from);
    }
  };
  for (Whole y = 0; y < field.high; ++y) mean(y * field.wide, 1, field.wide);
  for (Whole x = 0; x < field.wide; ++x) mean(x, field.wide, field.high);
}
