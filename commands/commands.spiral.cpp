// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <numbers>

#include "commands.spiral.hpp"

namespace {
constexpr Float WHOLE = 2.0f * std::numbers::pi_v<Float>;
}  // namespace

auto PHOTO::COMMANDS::spiral(PICTURE::Size size, Whole tip, Whole apart)
  -> Spiral {
  const Wide half = Wide(tip) / 2;
  const PICTURE::Cell middle{Wide(size.w) / 2 - half, Wide(size.h) / 2 - half};
  return {
    .middle = middle,
    .at = middle,
    .pitch = std::max(Float(tip) / 2.0f, 1.0f),
    .apart = std::max(Float(apart), 1.0f)};
}

auto PHOTO::COMMANDS::next(Spiral &spiral) -> PICTURE::Cell {
  const auto reach = [&] { return spiral.pitch * spiral.turned / ::WHOLE; };
  spiral.turned += spiral.apart / std::max(reach(), spiral.pitch);
  const Float far = reach();
  spiral.at = {
    spiral.middle.x + std::llround(far * std::cos(spiral.turned)),
    spiral.middle.y + std::llround(far * std::sin(spiral.turned))};
  return spiral.at;
}
