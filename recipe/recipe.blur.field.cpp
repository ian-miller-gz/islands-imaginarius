// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>
#include <utility>

#include "recipe.blur.hpp"
#include "recipe.chance.hpp"

namespace {
using namespace PHOTO;

constexpr Whole HALVINGS = 6;
constexpr Float NEAR = 32.0f;
constexpr std::uint32_t SEED = 0x67726169u;

auto coarser(Float radius) -> Whole {
  Whole times = 0;
  if (radius <= ::NEAR) return times;
  while (times < ::HALVINGS && Float(Whole{32} << times) <= radius) ++times;
  return times;
}

}  // namespace

void PHOTO::RECIPE::BLUR::each(
  Field &field, const std::function<void(Plane &plane)> &act) {
  const auto [from, to] = field.window;
  for (auto *cells : {&field.red, &field.green, &field.blue, &field.alpha}) {
    Plane plane{Whole(to.x - from.x), Whole(to.y - from.y), std::move(*cells)};
    act(plane);
    *cells = std::move(plane.cells);
  }
}

auto PHOTO::RECIPE::BLUR::grown(
  const PICTURE::Window &window, Whole times, Whole halo) -> PICTURE::Window {
  const Integer more = Integer(halo);
  const auto [from, to] = window;
  return {
    {(from.x >> times) - more, (from.y >> times) - more},
    {-(-to.x >> times) + more, -(-to.y >> times) + more}};
}

void PHOTO::RECIPE::BLUR::gaussian(Reader &from, Float sigma, Field &to) {
  const Whole times = BLUR::times(sigma);
  const Vector<Float> weights = BLUR::weights(left(sigma, times));
  Field near;
  coarse(from, times, grown(to.window, times, weights.size()), near);
  each(near, [&](Plane &plane) {
    across(plane, weights);
    down(plane, weights);
  });
  enlarged(near, times, to);
}

void PHOTO::RECIPE::BLUR::box(Reader &from, Float radius, Field &to) {
  const Whole times = ::coarser(radius);
  const Float side = (2.0f * radius + 1.0f) / Float(Whole{1} << times);
  const Float rest = std::max((side - 1.0f) / 2.0f, 0.0f);
  Field near;
  coarse(from, times, grown(to.window, times, Whole(rest) + 2), near);
  each(near, [&](Plane &plane) { box(plane, rest); });
  enlarged(near, times, to);
}

auto PHOTO::RECIPE::BLUR::grain(Integer x, Integer y) -> Float {
  const Float one = chance(std::uint32_t(x), std::uint32_t(y), ::SEED);
  return (one - 0.5f) * 0.98f / 255.0f;
}

void PHOTO::RECIPE::BLUR::grained(Field &field) {
  const auto [from, to] = field.window;
  Whole at = 0;
  for (Integer y = from.y; y < to.y; ++y)
    for (Integer x = from.x; x < to.x; ++x, ++at) {
      const Float more = grain(x, y) * field.alpha[at];
      field.red[at] += more;
      field.green[at] += more;
      field.blue[at] += more;
    }
}

auto PHOTO::RECIPE::BLUR::shrunk(Float length, Whole level) -> Float {
  return length / Float(Whole{1} << level);
}
