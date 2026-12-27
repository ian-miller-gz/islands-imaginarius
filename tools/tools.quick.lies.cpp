// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "tools.quick.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr double AWAY = 4;
constexpr Whole PART = 4;

auto beside(Spot at, Spot from, Spot to) -> double {
  const double x = to.x - from.x, y = to.y - from.y;
  const double length = x * x + y * y;
  const double along =
    length > 0
      ? std::clamp(((at.x - from.x) * x + (at.y - from.y) * y) / length, 0., 1.)
      : 0.;
  const double across = at.x - from.x - along * x;
  const double down = at.y - from.y - along * y;
  return across * across + down * down;
}

auto nearest(Spot at, const Vector<Spot> &spots) -> double {
  double least = beside(at, spots.front(), spots.front());
  for (Whole one = 1; one < spots.size(); ++one)
    least = std::min(least, ::beside(at, spots[one - 1], spots[one]));
  return std::sqrt(least);
}

}  // namespace

void PHOTO::TOOLS::QUICK::tell(
  Field &field, const Vector<Spot> &spots, Float firm,
  const WORK::Share &share) {
  const double half = std::max(double(field.tip) / 2, 0.75);
  const double core = std::max(half * firm, 0.75);
  const double part = double(std::min(field.wide, field.high) / ::PART);
  const double away =
    std::max(std::min(::AWAY * double(field.tip), part), half);
  field.lies.resize(field.wide * field.high);
  static_cast<void>(share(field.high, [&](Whole y) {
    const double down = double(field.window.from.y + Integer(y)) + 0.5;
    for (Whole x = 0; x < field.wide; ++x) {
      const double over = double(field.window.from.x + Integer(x)) + 0.5;
      const double far = ::nearest({over, down}, spots);
      field.lies[y * field.wide + x] = Byte(
        (far <= core ? CORE : 0) | (far <= half ? TIP : 0) |
        (far > away ? FAR : 0));
    }
    return true;
  }));
}
