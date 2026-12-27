// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <cmath>
#include <numbers>

#include "recipe.gradient.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE::GRADIENT;

constexpr Float ROUND = 2.0f * std::numbers::pi_v<Float>;

template <Form FORM>
auto part(Float along, Float across) -> Float {
  if constexpr (FORM == LINEAR) return along;
  if constexpr (FORM == RADIAL)
    return std::sqrt(along * along + across * across);
  if constexpr (FORM == ANGLE) {
    const Float turn = -std::atan2(across, along) / ::ROUND;
    return turn < 0.0f ? turn + 1.0f : turn;
  }
  if constexpr (FORM == REFLECTED) return std::fabs(along);
  return std::fabs(along) + std::fabs(across);
}

template <Form FORM>
void ranged(const Ends &ends, Float x, Float y, std::span<Float> row) {
  const Float w = ends.bx - ends.ax, h = ends.by - ends.ay;
  const Float square = w * w + h * h, down = y - ends.ay;
  for (Whole at = 0; at < row.size(); ++at) {
    const Float over = x + Float(at) - ends.ax;
    const Float one = ::part<FORM>(
      (over * w + down * h) / square, (down * w - over * h) / square);
    const Float least = one > 0.0f ? one : 0.0f;
    row[at] = least < 1.0f ? least : 1.0f;
  }
}

constexpr void (*READ[])(const Ends &, Float, Float, std::span<Float>) = {
  ::ranged<LINEAR>, ::ranged<RADIAL>, ::ranged<ANGLE>, ::ranged<REFLECTED>,
  ::ranged<DIAMOND>};

}  // namespace

void PHOTO::RECIPE::GRADIENT::places(
  Form form, const Ends &ends, Float x, Float y, std::span<Float> row) {
  if (ends.ax != ends.bx || ends.ay != ends.by)
    return ::READ[form](ends, x, y, row);
  for (Float &one : row) one = 0.0f;
}

auto PHOTO::RECIPE::GRADIENT::place(
  Form form, const Ends &ends, Float x, Float y) -> Float {
  Float made = 0;
  places(form, ends, x, y, {&made, 1});
  return made;
}
