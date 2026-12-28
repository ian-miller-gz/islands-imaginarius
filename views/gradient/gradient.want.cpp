// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <utility>

#include "gradient.hpp"

namespace {

constexpr Float LEAST = 2.0f;
constexpr Float HUNDRED = 100.0f;

}  // namespace

auto PHOTO::VIEWS::GRADIENT::apart(const Act &act) -> Flag {
  const auto &[ax, ay, bx, by] = act.ends;
  const Float scale = VIEWPORTS::GET::standing(act.region).scale;
  return std::hypot(bx - ax, by - ay) * scale >= ::LEAST;
}

auto PHOTO::VIEWS::GRADIENT::wanted(const Act &now) -> BAKE::Want {
  SHEET::Values values = now.values;
  const auto &[ax, ay, bx, by] = now.ends;
  values.insert(values.end(), {ax, ay, bx, by});
  const Float part = Float(now.opacity) / ::HUNDRED;
  return {
    .rule = RECIPE::made(RECIPE::GRADIENT::NAME, std::move(values)),
    .blend = now.blend,
    .opacity =
      PICTURE::Channel(std::llround(part * Float(PHOTO::PALETTE::WHOLE)))};
}
