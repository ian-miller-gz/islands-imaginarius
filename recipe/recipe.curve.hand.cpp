// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "recipe.curve.hpp"

namespace {
using namespace PHOTO;
using RECIPE::CURVE::Knot, RECIPE::CURVE::Knots;

constexpr Float FULL = 255.0f, APART = 1.0f;

auto counted(const SHEET::Values &values, Whole at) -> Whole {
  if (at >= values.size() || !(values[at] >= 1.0f)) return 0;
  const Float room = Float((values.size() - at - 1) / 2);
  return values[at] <= room ? Whole(values[at]) : 0;
}

auto held(Knot knot) -> Knot {
  return {
    std::clamp(knot.in, 0.0f, ::FULL), std::clamp(knot.out, 0.0f, ::FULL)};
}

auto far(const Knot &one, const Knot &other) -> Float {
  const Float wide = one.in - other.in, high = one.out - other.out;
  return wide * wide + high * high;
}

}  // namespace

auto PHOTO::RECIPE::CURVE::knots(const SHEET::Values &values, Whole at)
  -> Knots {
  Knots made(::counted(values, at));
  for (Whole one = 0; one < made.size(); ++one)
    made[one] = {values[at + 1 + one * 2], values[at + 2 + one * 2]};
  std::ranges::stable_sort(made, {}, &Knot::in);
  return made;
}

void PHOTO::RECIPE::CURVE::put(
  SHEET::Values &values, Whole at, const Knots &knots) {
  SHEET::Values run = {Float(knots.size())};
  for (const auto &[in, out] : knots) {
    run.push_back(in);
    run.push_back(out);
  }
  const Whole from = std::min(at, values.size());
  const Whole to =
    std::min(from + 1 + ::counted(values, at) * 2, values.size());
  const auto place =
    values.erase(values.begin() + Integer(from), values.begin() + Integer(to));
  values.insert(place, run.begin(), run.end());
}

auto PHOTO::RECIPE::CURVE::near(const Knots &knots, Knot place, Float reach)
  -> Whole {
  const auto nearest = std::ranges::min_element(
    knots, {}, [&](const Knot &knot) { return ::far(knot, place); });
  if (nearest == knots.end() || ::far(*nearest, place) > reach * reach)
    return NONE;
  return Whole(nearest - knots.begin());
}

auto PHOTO::RECIPE::CURVE::added(const Knots &knots, Knot place) -> Knots {
  const Knot held = ::held(place);
  for (Whole one = 0; one < knots.size(); ++one)
    if (std::abs(knots[one].in - held.in) < ::APART)
      return moved(knots, one, held);
  if (knots.size() >= MOST) return knots;
  Knots made = knots;
  made.insert(std::ranges::upper_bound(made, held.in, {}, &Knot::in), held);
  return made;
}

auto PHOTO::RECIPE::CURVE::moved(const Knots &knots, Whole knot, Knot place)
  -> Knots {
  if (knot >= knots.size()) return knots;
  Knots made = knots;
  const Float least = knot == 0 ? 0.0f : knots[knot - 1].in + ::APART;
  const Float most =
    knot + 1 == knots.size() ? ::FULL : knots[knot + 1].in - ::APART;
  if (least <= most) made[knot].in = std::clamp(place.in, least, most);
  made[knot].out = ::held(place).out;
  return made;
}

auto PHOTO::RECIPE::CURVE::without(const Knots &knots, Whole knot) -> Knots {
  Knots made = knots;
  if (knot < made.size() && made.size() > 2)
    made.erase(made.begin() + Integer(knot));
  return made;
}
