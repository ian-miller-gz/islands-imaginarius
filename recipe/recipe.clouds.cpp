// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "recipe.clouds.hpp"

#include <cmath>

namespace {
using namespace PHOTO;
using RECIPE::Field;

constexpr Float FULL = 255.0f;
constexpr Float BLACK = 0x000000, WHITE = 0xffffff, SEEDS = 65535;

struct Shades {
  std::array<Float, 3> ground{}, ink{};
  Whole seed = 0;
};

auto shades(const PICTURE::Recipe &recipe) -> Shades {
  const SHEET::Sheet &sheet = RECIPE::row(recipe.name)->sheet;
  const auto colour = [&](STRING::Hot field) {
    const Whole at =
      SHEET::place(sheet, SHEET::find(sheet, field), 0, recipe.values);
    return std::array<Float, 3>{
      recipe.values[at] / ::FULL, recipe.values[at + 1] / ::FULL,
      recipe.values[at + 2] / ::FULL};
  };
  return {
    colour("ground"), colour("ink"), Whole(RECIPE::told(recipe, "chance"))};
}

auto blend(const Shades &shades, Whole channel, Float part) -> Float {
  const Float ground = shades.ground[channel];
  return ground + (shades.ink[channel] - ground) * part;
}

void cover(const Shades &shades, const Vector<Float> &parts, Field &to) {
  for (Whole at = 0; at < parts.size(); ++at) {
    to.red[at] = ::blend(shades, 0, parts[at]);
    to.green[at] = ::blend(shades, 1, parts[at]);
    to.blue[at] = ::blend(shades, 2, parts[at]);
    to.alpha[at] = 1.0f;
  }
}

void differ(
  const Shades &shades, const Vector<Float> &parts, const Field &from,
  Field &to) {
  for (Whole at = 0; at < parts.size(); ++at) {
    const Float alpha = from.alpha[at];
    const auto less = [&](Float own, Whole channel) {
      return std::fabs(own - ::blend(shades, channel, parts[at]) * alpha);
    };
    to.red[at] = less(from.red[at], 0);
    to.green[at] = less(from.green[at], 1);
    to.blue[at] = less(from.blue[at], 2);
    to.alpha[at] = alpha;
  }
}

template <Flag DIFFERENCE>
auto kernel(const PICTURE::Recipe &recipe, const RECIPE::Place &place)
  -> RECIPE::Kernel {
  return [=, shades = ::shades(recipe)](const Field &from, Field &to) {
    const auto parts = RECIPE::CLOUDS::laid(to.window, place, shades.seed);
    if constexpr (DIFFERENCE)
      ::differ(shades, parts, from, to);
    else
      ::cover(shades, parts, to);
  };
}

auto sheet(STRING::Hot name, STRING::Hot title) -> SHEET::Sheet {
  return {
    name,
    title,
    {{.id = "ink", .kind = SHEET::COLOUR, .resting = ::BLACK},
     {.id = "ground", .kind = SHEET::COLOUR, .resting = ::WHITE},
     {.id = "chance", .least = 0, .most = ::SEEDS}}};
}

const Flag filed =
  RECIPE::offer(
    {.sheet = ::sheet("clouds", "clouds.title"),
     .use = RECIPE::MAKE,
     .menu = "filter.render",
     .rank = 10,
     .kernel = ::kernel<false>}) &&
  RECIPE::offer(
    {.sheet = ::sheet("clouds.difference", "clouds.difference.title"),
     .use = RECIPE::SPREAD,
     .menu = "filter.render",
     .rank = 20,
     .kernel = ::kernel<true>});

}  // namespace
