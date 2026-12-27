// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "recipe.blur.hpp"

namespace {
using namespace PHOTO;

constexpr Whole HALVINGS = 6;
constexpr Float LEAST = 0.3f;

}  // namespace

auto PHOTO::RECIPE::BLUR::times(Float sigma) -> Whole {
  Whole times = 0;
  while (times < ::HALVINGS && Float(Whole{8} << times) <= sigma) ++times;
  return times;
}

auto PHOTO::RECIPE::BLUR::left(Float sigma, Whole times) -> Float {
  if (times == 0) return sigma;
  const Float shrunk = Float(Whole{1} << times), square = shrunk * shrunk;
  const Float rest = sigma * sigma - (square - 1.0f) / 12.0f - square / 6.0f;
  return std::sqrt(std::max(rest, 0.0f)) / shrunk;
}

auto PHOTO::RECIPE::BLUR::weights(Float sigma) -> Vector<Float> {
  if (!(sigma >= ::LEAST)) return {1.0f};
  const Whole reach = Whole(std::ceil(3.0f * sigma));
  Vector<double> parts;
  double sum = 0;
  for (Whole at = 0; at <= reach; ++at) {
    const double away = double(at) / double(sigma);
    parts.push_back(std::exp(-0.5 * away * away));
    sum += at == 0 ? 1.0 : 2.0 * parts.back();
  }
  Vector<Float> made;
  for (const double part : parts) made.push_back(Float(part / sum));
  return made;
}

void PHOTO::RECIPE::BLUR::across(Plane &plane, const Vector<Float> &weights) {
  const Whole reach = weights.size() - 1, wide = plane.w;
  if (reach == 0) return;
  Vector<Float> line(wide + 2 * reach);
  for (Whole y = 0; y < plane.h; ++y) {
    Float *to = plane.cells.data() + y * wide;
    std::fill_n(line.begin(), reach, to[0]);
    std::copy_n(to, wide, line.begin() + Integer(reach));
    std::fill_n(line.end() - Integer(reach), reach, to[wide - 1]);
    const Float *from = line.data() + reach;
    for (Whole x = 0; x < wide; ++x) to[x] = weights[0] * from[x];
    for (Whole at = 1; at <= reach; ++at) {
      const Float *west = from - at, *east = from + at;
      const Float weight = weights[at];
      for (Whole x = 0; x < wide; ++x) to[x] += weight * (west[x] + east[x]);
    }
  }
}

void PHOTO::RECIPE::BLUR::down(Plane &plane, const Vector<Float> &weights) {
  const Whole reach = weights.size() - 1, wide = plane.w;
  if (reach == 0) return;
  const Vector<Float> from = plane.cells;
  const auto row = [&](Integer y) {
    const Integer held = std::clamp<Integer>(y, 0, Integer(plane.h) - 1);
    return from.data() + Whole(held) * wide;
  };
  for (Whole y = 0; y < plane.h; ++y) {
    Float *to = plane.cells.data() + y * wide;
    for (Whole x = 0; x < wide; ++x) to[x] *= weights[0];
    for (Whole at = 1; at <= reach; ++at) {
      const Float *north = row(Integer(y) - Integer(at));
      const Float *south = row(Integer(y + at));
      const Float weight = weights[at];
      for (Whole x = 0; x < wide; ++x) to[x] += weight * (north[x] + south[x]);
    }
  }
}

void PHOTO::RECIPE::BLUR::gaussian(Plane &plane, Float sigma) {
  const Whole times = BLUR::times(sigma);
  const Vector<Float> weights = BLUR::weights(left(sigma, times));
  Plane small = halved(plane, times);
  across(small, weights);
  down(small, weights);
  enlarged(small, times, plane);
}
