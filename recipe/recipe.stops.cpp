// SPDX-License-Identifier: AGPL-3.0-or-later
#include "recipe.stops.hpp"

#include <algorithm>

namespace {
using namespace PHOTO;
using RECIPE::STOPS::Ramp;

constexpr Float FULL = 255.0f;

auto counted(const SHEET::Values &values, Whole at, Whole wide) -> Whole {
  if (at >= values.size() || !(values[at] >= 0)) return NONE;
  const Whole left = values.size() - at - 1;
  if (values[at] > Float(left)) return NONE;
  const Whole count = Whole(values[at]);
  return count * wide > left ? NONE : count;
}

auto span(const SHEET::Values &values, Whole at) -> Whole {
  const Whole stops = ::counted(values, at, 4);
  if (stops == NONE) return 0;
  const Whole veils = ::counted(values, at + 1 + 4 * stops, 2);
  return veils == NONE ? 0 : 2 + 4 * stops + 2 * veils;
}

}  // namespace

auto PHOTO::RECIPE::STOPS::ramp(const SHEET::Values &values, Whole at) -> Ramp {
  Ramp made;
  if (::span(values, at) == 0) return made;
  const Float *from = &values[at];
  for (Whole left = Whole(*from++); left > 0; --left, from += 4)
    made.stops.push_back(
      {from[0], {from[1] / ::FULL, from[2] / ::FULL, from[3] / ::FULL}});
  for (Whole left = Whole(*from++); left > 0; --left, from += 2)
    made.veils.push_back({from[0], from[1]});
  return made;
}

void PHOTO::RECIPE::STOPS::put(
  SHEET::Values &values, Whole at, const Ramp &ramp) {
  SHEET::Values made(
    values.begin(), values.begin() + std::min(at, values.size()));
  made.push_back(Float(ramp.stops.size()));
  for (const auto &[place, colour] : ramp.stops)
    made.insert(
      made.end(), {place, colour.red * ::FULL, colour.green * ::FULL,
                   colour.blue * ::FULL});
  made.push_back(Float(ramp.veils.size()));
  for (const auto &[place, opacity] : ramp.veils)
    made.insert(made.end(), {place, opacity});
  for (Whole one = at + ::span(values, at); one < values.size(); ++one)
    made.push_back(values[one]);
  values = std::move(made);
}
