// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "recipe.curve.hpp"

#include <algorithm>
#include <utility>

namespace {
using namespace PHOTO;
using RECIPE::CURVE::Knot, RECIPE::CURVE::Knots;

constexpr Float FULL = 255.0f;
constexpr Float APART = 0.01f;

auto apart(Knots knots) -> Knots {
  std::ranges::stable_sort(knots, {}, &Knot::in);
  Knots made;
  for (const Knot &knot : knots) {
    if (!made.empty() && knot.in - made.back().in < ::APART) made.pop_back();
    made.push_back(knot);
  }
  return made;
}

auto slope(const Knot &from, const Knot &to) -> Float {
  return (to.out - from.out) / (to.in - from.in);
}

auto bent(const Knots &knots) -> Vector<Float> {
  const Whole count = knots.size();
  Vector<Float> bends(count, 0.0f), shares(count, 0.0f);
  for (Whole one = 1; one + 1 < count; ++one) {
    const Knot &knot = knots[one], &from = knots[one - 1], &to = knots[one + 1];
    const Float before = knot.in - from.in, after = to.in - knot.in;
    const Float turn = 6.0f * (::slope(knot, to) - ::slope(from, knot));
    const Float whole = 2.0f * (before + after) - before * shares[one - 1];
    shares[one] = after / whole;
    bends[one] = (turn - before * bends[one - 1]) / whole;
  }
  for (Whole one = count; one-- > 1;)
    bends[one - 1] -= shares[one - 1] * bends[one];
  return bends;
}

}  // namespace

auto PHOTO::RECIPE::CURVE::spline(Knots knots) -> Spline {
  Knots clean = ::apart(std::move(knots));
  Vector<Float> bends = ::bent(clean);
  return {std::move(clean), std::move(bends)};
}

auto PHOTO::RECIPE::CURVE::at(const Spline &spline, Float in) -> Float {
  const auto &[knots, bends] = spline;
  if (knots.empty()) return std::clamp(in, 0.0f, ::FULL);
  const auto next = std::ranges::upper_bound(knots, in, {}, &Knot::in);
  if (next == knots.begin() || next == knots.end())
    return std::clamp(
      next == knots.end() ? knots.back().out : next->out, 0.0f, ::FULL);
  const Whole to = Whole(next - knots.begin()), from = to - 1;
  const Float run = next->in - knots[from].in;
  const Float back = (next->in - in) / run, on = 1.0f - back;
  const Float bend =
    (back * back * back - back) * bends[from] + (on * on * on - on) * bends[to];
  return std::clamp(
    back * knots[from].out + on * next->out + bend * run * run / 6.0f, 0.0f,
    ::FULL);
}
