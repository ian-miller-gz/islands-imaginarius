// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <numbers>
#include <utility>

#include "recipe.figure.box.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE;
using PHOTO::PATH::Turn;

constexpr double HALF = 180;
constexpr double SQUARE = 1e-6;

auto upright(const Turn &turn) -> Flag {
  const double most = std::max(
    {std::abs(turn.a), std::abs(turn.b), std::abs(turn.c), std::abs(turn.d)});
  const Flag along = std::abs(turn.b) + std::abs(turn.c) <= most * ::SQUARE;
  const Flag across = std::abs(turn.a) + std::abs(turn.d) <= most * ::SQUARE;
  return along || across;
}

auto headed(const Turn &all) -> double {
  const Flag along = std::abs(all.d) > std::abs(all.c);
  if (along) return all.d < 0 ? ::HALF : 0;
  return all.c < 0 ? ::HALF / 2 : -::HALF / 2;
}

auto turned(const PICTURE::Rule &rule, const Turn &turn, Flag head)
  -> PICTURE::Rule {
  FIGURE::Box box = FIGURE::boxed(rule);
  const Turn all = FIGURE::joined(FIGURE::placing(*rule), turn);
  const FIGURE::Scale scale = FIGURE::scale(turn);
  box.middle = PHOTO::PATH::turned(box.middle, turn);
  if (::upright(all)) {
    const auto [w, h] = std::pair{box.w, box.h};
    box.w = std::abs(all.a) * w + std::abs(all.c) * h;
    box.h = std::abs(all.b) * w + std::abs(all.d) * h;
    box.angle = head ? ::headed(all) : 0;
    if (box.angle != 0 && box.angle != ::HALF) std::swap(box.w, box.h);
    return FIGURE::seated(FIGURE::scaled(rule, scale), box);
  }
  if (!scale.even || scale.by <= 0) return FIGURE::freed(rule, turn);
  const Flag mirrored = turn.a * turn.d < turn.b * turn.c;
  const double half = mirrored && head ? ::HALF : 0;
  const double by =
    std::atan2(turn.b, turn.a) * ::HALF / std::numbers::pi + half;
  box.w *= scale.by;
  box.h *= scale.by;
  box.angle =
    std::remainder(mirrored ? by - box.angle : by + box.angle, 2 * ::HALF);
  return FIGURE::seated(FIGURE::scaled(rule, scale), box);
}

}  // namespace

auto PHOTO::RECIPE::FIGURE::turned(const PICTURE::Rule &rule, const Turn &turn)
  -> PICTURE::Rule {
  return ::turned(rule, turn, false);
}

auto PHOTO::RECIPE::FIGURE::pointed(const PICTURE::Rule &rule, const Turn &turn)
  -> PICTURE::Rule {
  return ::turned(rule, turn, true);
}
