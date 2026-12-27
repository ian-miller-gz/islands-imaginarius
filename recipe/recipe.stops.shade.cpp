// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "recipe.stops.hpp"

namespace {
using namespace PHOTO;
using RECIPE::STOPS::Stop, RECIPE::STOPS::Veil;

constexpr Float FULL = 255.0f, HUNDRED = 100.0f;

template <typename Type>
struct Pair {
  const Type &from, &to;
  Float part = 0.0f;
};

template <typename Type>
auto round(const Vector<Type> &all, Float place) -> Pair<Type> {
  const auto next = std::ranges::upper_bound(all, place, {}, &Type::place);
  if (next == all.begin()) return {all.front(), all.front()};
  if (next == all.end()) return {all.back(), all.back()};
  const Type &from = *(next - 1);
  return {from, *next, (place - from.place) / (next->place - from.place)};
}

auto mix(Float one, Float other, Float part) -> Float {
  return one + (other - one) * part;
}

}  // namespace

auto PHOTO::RECIPE::STOPS::sorted(Ramp ramp) -> Ramp {
  std::ranges::stable_sort(ramp.stops, {}, &Stop::place);
  std::ranges::stable_sort(ramp.veils, {}, &Veil::place);
  return ramp;
}

auto PHOTO::RECIPE::STOPS::colour(const Ramp &ramp, Float place)
  -> TONE::Three {
  if (ramp.stops.empty()) return {};
  const auto &[from, to, part] = ::round(ramp.stops, place);
  return {
    ::mix(from.colour.red, to.colour.red, part),
    ::mix(from.colour.green, to.colour.green, part),
    ::mix(from.colour.blue, to.colour.blue, part)};
}

auto PHOTO::RECIPE::STOPS::opacity(const Ramp &ramp, Float place) -> Float {
  if (ramp.veils.empty()) return ::HUNDRED;
  const auto &[from, to, part] = ::round(ramp.veils, place);
  return ::mix(from.opacity, to.opacity, part);
}

auto PHOTO::RECIPE::STOPS::colours(const Ramp &ramp)
  -> std::array<TONE::Three, 257> {
  std::array<TONE::Three, 257> made{};
  const Ramp stands = sorted(ramp);
  for (Whole one = 0; one < made.size(); ++one)
    made[one] =
      colour(stands, Float(std::min<Whole>(one, 255)) / ::FULL * ::HUNDRED);
  return made;
}
