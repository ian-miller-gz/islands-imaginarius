// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>
#include <numbers>

#include "recipe.chance.hpp"
#include "recipe.vignette.hpp"

namespace {
using namespace PHOTO;
using RECIPE::Field;

constexpr Float CORNER = 1.0f / std::numbers::sqrt2_v<Float>;
constexpr Float FARTHEST = 0.9f;
constexpr Float NARROWEST = 0.05f;
constexpr Float GRAIN = 0.98f / 255.0f;

struct Mix {
  Float amount = 0, weight = 0, grain = 0;
};

auto mixed(Float colour, Float alpha, const Mix &mix) -> Float {
  const Float room = mix.amount < 0 ? colour : alpha - colour;
  const Float made = colour + room * mix.amount * mix.weight;
  return std::clamp(made + mix.grain * alpha, 0.0f, alpha);
}

}  // namespace

auto PHOTO::RECIPE::VIGNETTE::oval(
  const PICTURE::Window &bounds, Float midpoint, Float roundness, Float feather)
  -> Oval {
  const Float wide = std::max(Float(bounds.to.x - bounds.from.x) / 2, 0.5f);
  const Float deep = std::max(Float(bounds.to.y - bounds.from.y) / 2, 0.5f);
  const Float mean = (wide + deep) / 2, round = std::max(roundness, 0.0f);
  return {
    .x = Float(bounds.from.x + bounds.to.x) / 2,
    .y = Float(bounds.from.y + bounds.to.y) / 2,
    .wide = wide + (mean - wide) * round,
    .deep = deep + (mean - deep) * round,
    .square = std::max(-roundness, 0.0f),
    .start = ::FARTHEST * midpoint,
    .span = std::max(::NARROWEST, feather)};
}

auto PHOTO::RECIPE::VIGNETTE::weight(const Oval &oval, Float x, Float y)
  -> Float {
  const Float wide = std::fabs(x - oval.x) / oval.wide;
  const Float deep = std::fabs(y - oval.y) / oval.deep;
  const Float round = std::sqrt(wide * wide + deep * deep) * ::CORNER;
  const Float away = round + (std::max(wide, deep) - round) * oval.square;
  const Float part = std::clamp((away - oval.start) / oval.span, 0.0f, 1.0f);
  return part * part * (3.0f - 2.0f * part);
}

void PHOTO::RECIPE::VIGNETTE::lay(
  const Field &from, const Oval &oval, Float amount, Field &to) {
  Whole at = 0;
  for (Integer y = to.window.from.y; y < to.window.to.y; ++y)
    for (Integer x = to.window.from.x; x < to.window.to.x; ++x, ++at) {
      const Float alpha = from.alpha[at];
      const Float drawn = chance(std::uint32_t(x), std::uint32_t(y), 0);
      const ::Mix mix{
        amount, weight(oval, Float(x) + 0.5f, Float(y) + 0.5f),
        (drawn - 0.5f) * ::GRAIN};
      to.red[at] = ::mixed(from.red[at], alpha, mix);
      to.green[at] = ::mixed(from.green[at], alpha, mix);
      to.blue[at] = ::mixed(from.blue[at], alpha, mix);
      to.alpha[at] = alpha;
    }
}
