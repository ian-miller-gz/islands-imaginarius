// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "recipe.emboss.hpp"

namespace {
using namespace PHOTO;
using RECIPE::Field;

constexpr Float MIDDLE = 128.0f / 255.0f;

struct Shift {
  std::array<Float, 4> parts{};
  std::array<Integer, 4> steps{};
};

auto shift(Float x, Float y, Integer stride) -> Shift {
  const Float west = std::floor(x), north = std::floor(y);
  const Float wide = x - west, deep = y - north;
  const Integer first = Integer(north) * stride + Integer(west);
  return {
    {(1 - wide) * (1 - deep), wide * (1 - deep), (1 - wide) * deep,
     wide * deep},
    {first, first + 1, first + stride, first + stride + 1}};
}

auto seen(const Float *at, const Shift &shift) -> Float {
  return at[shift.steps[0]] * shift.parts[0] +
         at[shift.steps[1]] * shift.parts[1] +
         at[shift.steps[2]] * shift.parts[2] +
         at[shift.steps[3]] * shift.parts[3];
}

struct Pair {
  Shift lit, dark;
  Float amount = 1;
};

void raise(
  const Float *from, const Float *alpha, const Pair &pair, Float *to,
  Whole count) {
  for (Whole at = 0; at < count; ++at) {
    const Float own = alpha[at];
    const Float lit = ::seen(alpha + at, pair.lit);
    const Float dark = ::seen(alpha + at, pair.dark);
    const Float mine = own > 0 ? from[at] / own : 0.0f;
    const Float one = lit > 0 ? ::seen(from + at, pair.lit) / lit : mine;
    const Float two = dark > 0 ? ::seen(from + at, pair.dark) / dark : mine;
    to[at] = std::clamp(::MIDDLE + pair.amount * (one - two), 0.0f, 1.0f) * own;
  }
}

}  // namespace

void PHOTO::RECIPE::EMBOSS::lay(
  const Field &from, const Slope &slope, Field &to) {
  const PICTURE::Window &given = from.window, &made = to.window;
  const Integer stride = given.to.x - given.from.x;
  const Whole count = Whole(made.to.x - made.from.x);
  const ::Pair pair{
    ::shift(-slope.x, -slope.y, stride), ::shift(slope.x, slope.y, stride),
    slope.amount};
  Whole at =
    Whole((made.from.y - given.from.y) * stride + made.from.x - given.from.x);
  for (Whole next = 0; next < to.alpha.size(); next += count) {
    const Float *alpha = &from.alpha[at];
    ::raise(&from.red[at], alpha, pair, &to.red[next], count);
    ::raise(&from.green[at], alpha, pair, &to.green[next], count);
    ::raise(&from.blue[at], alpha, pair, &to.blue[next], count);
    std::copy_n(alpha, count, &to.alpha[next]);
    at += Whole(stride);
  }
}
