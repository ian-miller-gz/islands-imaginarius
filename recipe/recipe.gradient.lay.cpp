// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "../palette.hpp"
#include "recipe.gradient.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE::GRADIENT;

constexpr Whole SIDE = 8, ALPHA = 3;
constexpr Float FULL = 255.0f, RANKS = 64.0f;
constexpr Whole OVER[] = {0, 3, 5, 6}, DOWN[] = {0, 5, 2, 7};

using Grain = std::array<Float, SIDE * SIDE>;

auto grained(Flag dither) -> std::array<Grain, 4> {
  std::array<Grain, 4> made{};
  if (!dither) return made;
  for (Whole channel = 0; channel < made.size(); ++channel)
    for (Whole at = 0; at < SIDE * SIDE; ++at) {
      const Whole x = (at % SIDE + ::OVER[channel]) % SIDE;
      const Whole y = (at / SIDE + ::DOWN[channel]) % SIDE;
      const Float rank = Float(PALETTE::BAYER::rank(SIDE, x, y));
      made[channel][at] = ((rank + 0.5f) / ::RANKS - 0.5f) / ::FULL;
    }
  return made;
}

void shaded(
  const std::array<Float, Shades::STEPS + 2> &table, const Float *grain,
  Integer from, std::span<const Float> places, Float *to) {
  for (Whole at = 0; at < places.size(); ++at) {
    const Float along = places[at] * Float(Shades::STEPS);
    const Whole step = Whole(std::uint32_t(along));
    const Float value =
      table[step] + (table[step + 1] - table[step]) * (along - Float(step));
    const Float put =
      value + grain[(std::uint32_t(from) + std::uint32_t(at)) % SIDE];
    const Flag whole = value <= 0.0f || value >= 1.0f;
    const Float least = put > 0.0f ? put : 0.0f;
    to[at] = whole ? value : least < 1.0f ? least : 1.0f;
  }
}

}  // namespace

void PHOTO::RECIPE::GRADIENT::lay(
  const Shades &shades, Form form, const Ends &ends, Flag dither, Field &to) {
  const auto &[from, end] = to.window;
  const auto grains = ::grained(dither);
  Vector<Float> places(Whole(end.x - from.x));
  Vector<Float> *planes[] = {&to.red, &to.green, &to.blue, &to.alpha};
  for (Integer y = from.y; y < end.y; ++y) {
    const Whole row = Whole(y - from.y) * places.size();
    RECIPE::GRADIENT::places(
      form, ends, Float(from.x) + 0.5f, Float(y) + 0.5f, places);
    for (Whole channel = 0; channel < grains.size(); ++channel)
      ::shaded(
        shades.channels[channel],
        &grains[channel][Whole(std::uint32_t(y) % SIDE) * SIDE], from.x,
        places, planes[channel]->data() + row);
    for (Whole at = row; at < row + places.size(); ++at)
      for (Whole channel = 0; channel < ::ALPHA; ++channel)
        (*planes[channel])[at] *= to.alpha[at];
  }
}
