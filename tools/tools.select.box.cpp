// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <cstdlib>

#include "tools.select.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::SELECT;
using PICTURE::Cell;

constexpr Float MOST = Float(3 * PICTURE::MOST);

struct Sides {
  Float wide = 1.0f, high = 1.0f;
};

auto whole(Float side) -> Float {
  return std::clamp(std::round(side), 1.0f, ::MOST);
}

auto pulled(Wide from, Wide to, Flag centred) -> Float {
  const Wide reach = std::abs(to - from);
  return Float(centred ? 2 * reach + 1 : reach + 1);
}

auto kept(const Sides &pulled, const Sides &ratio) -> Sides {
  if (pulled.wide * ratio.high >= pulled.high * ratio.wide)
    return {pulled.wide, ::whole(pulled.wide * ratio.high / ratio.wide)};
  return {::whole(pulled.high * ratio.wide / ratio.high), pulled.high};
}

auto sides(Cell from, Cell to, const Rule &rule) -> Sides {
  if (rule.style == FIXED) return {::whole(rule.wide), ::whole(rule.high)};
  const Sides free{
    ::pulled(from.x, to.x, rule.centred), ::pulled(from.y, to.y, rule.centred)};
  if (rule.style == RATIO) return ::kept(free, {rule.wide, rule.high});
  return rule.square ? ::kept(free, {}) : free;
}

auto placed(Wide from, Wide to, Whole wide, Flag centred) -> Wide {
  const Wide reach = Wide(wide) - 1;
  if (centred) return from - reach / 2;
  return to < from ? from - reach : from;
}

}  // namespace

auto PHOTO::TOOLS::SELECT::held(Cell cell, PICTURE::Size picture) -> Cell {
  constexpr Wide BEYOND = PICTURE::MOST;
  return {
    std::clamp(cell.x, -BEYOND, Wide(picture.w) - 1 + BEYOND),
    std::clamp(cell.y, -BEYOND, Wide(picture.h) - 1 + BEYOND)};
}

auto PHOTO::TOOLS::SELECT::box(Cell from, Cell to, const Rule &rule) -> Box {
  const auto [wide, high] = ::sides(from, to, rule);
  const Whole w = Whole(wide), h = Whole(high);
  const Cell at = rule.style == FIXED ? to : from;
  return {
    ::placed(at.x, to.x, w, rule.centred),
    ::placed(at.y, to.y, h, rule.centred), w, h};
}
