// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "recipe.edge.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using RECIPE::EDGE::Plane;
using RECIPE::EDGE::Shape;

constexpr Integer STEP = Integer(SIDE);
constexpr Float FULL = 255.0f;

template <typename Each>
auto walked(const Window &part, Size size, Each each) -> Flag {
  if (part.from.x >= part.to.x) return true;
  for (Integer y = part.from.y; y < part.to.y; y = (y / STEP + 1) * STEP)
    for (Integer x = part.from.x; x < part.to.x; x = (x / STEP + 1) * STEP)
      if (!each(seat(size, {x, y}), Cell{x, y})) return false;
  return true;
}

void row(const Channel *from, Float *to, Whole count, Flag turned) {
  const Float first = turned ? 1.0f : 0.0f;
  const Float by = turned ? -1.0f / ::FULL : 1.0f / ::FULL;
#pragma GCC ivdep
  for (Whole at = 0; at < count; ++at) to[at] = first + by * Float(from[at]);
}

}  // namespace

auto PHOTO::RECIPE::EDGE::held(const Window &window, Size size) -> Window {
  return {
    {std::max<Integer>(window.from.x, 0), std::max<Integer>(window.from.y, 0)},
    {std::min(window.to.x, Integer(size.w)),
     std::min(window.to.y, Integer(size.h))}};
}

auto PHOTO::RECIPE::EDGE::cut(const Shape &shape, const Window &window)
  -> Plane {
  const Whole wide = Whole(window.to.x - window.from.x);
  const Whole high = Whole(window.to.y - window.from.y);
  Plane made{
    wide, high, Vector<Float>(wide * high, shape.turned ? 1.0f : 0.0f)};
  const Window part = held(window, shape.size);
  static_cast<void>(::walked(part, shape.size, [&](Whole tile, Cell from) {
    const Shade held = shape.at(tile);
    if (!held) return true;
    const Integer east = std::min(part.to.x, (from.x / ::STEP + 1) * ::STEP);
    const Integer south = std::min(part.to.y, (from.y / ::STEP + 1) * ::STEP);
    for (Integer y = from.y; y < south; ++y)
      ::row(
        held->data() + Whole(y % ::STEP * ::STEP + from.x % ::STEP),
        made.cells.data() + Whole(y - window.from.y) * wide +
          Whole(from.x - window.from.x),
        Whole(east - from.x), shape.turned);
    return true;
  }));
  return made;
}

auto PHOTO::RECIPE::EDGE::even(const Shape &shape, const Window &window)
  -> std::optional<Float> {
  const Window part = held(window, shape.size);
  const Flag beyond = part.from != window.from || part.to != window.to;
  std::optional<Flag> all;
  if (beyond) all = false;
  const Flag same = ::walked(part, shape.size, [&](Whole tile, Cell) {
    const Shade held = shape.at(tile);
    if (held && held != whole()) return false;
    const Flag covered = held != nullptr;
    if (all && *all != covered) return false;
    all = covered;
    return true;
  });
  if (!same) return std::nullopt;
  return all.value_or(false) != shape.turned ? 1.0f : 0.0f;
}
