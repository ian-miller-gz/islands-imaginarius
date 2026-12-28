// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "../recipe.hpp"
#include "tools.edging.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using RECIPE::EDGE::Plane;
using RECIPE::EDGE::Shape;
namespace EDGE = RECIPE::EDGE;

constexpr Whole ACROSS = 4;
constexpr Float FULL = PALETTE::WHOLE;

auto shaped(const Cover &cover, Flag turned) -> Shape {
  return {
    cover.size, [&cover](Whole tile) { return PICTURE::shade(cover, tile); },
    turned};
}

auto grown(const Window &window, Whole by) -> Window {
  const Wide rim = Wide(by);
  return {
    {window.from.x - rim, window.from.y - rim},
    {window.to.x + rim, window.to.y + rim}};
}

auto widened(const Shape &shape, const Window &window, Float by) -> Plane {
  if (by <= 0.0f) return EDGE::cut(shape, window);
  const Whole rim = TOOLS::EDGING::rim(by);
  return EDGE::grown(EDGE::cut(shape, ::grown(window, rim)), by, rim);
}

auto shaded(const Plane &plane, Cell from, Cell corner, Size size) -> Shade {
  const Whole x = Whole(corner.x - from.x), y = Whole(corner.y - from.y);
  const Whole wide = std::min<Whole>(SIDE, size.w - Whole(corner.x));
  const Whole high = std::min<Whole>(SIDE, size.h - Whole(corner.y));
  Cells made{};
  for (Whole row = 0; row < high; ++row) {
    const Float *cells = plane.cells.data() + (y + row) * plane.w + x;
#pragma GCC ivdep
    for (Whole at = 0; at < wide; ++at)
      made[row * SIDE + at] =
        Channel(std::clamp(cells[at], 0.0f, 1.0f) * ::FULL + 0.5f);
  }
  return PICTURE::shade(made);
}

}  // namespace

auto PHOTO::TOOLS::EDGING::rim(Float reach) -> Whole {
  return reach <= 0.0f ? 0 : Whole(std::ceil(reach)) + 1;
}

auto PHOTO::TOOLS::EDGING::blocks(const Cover &shape, const Reach &reach)
  -> Vector<Block> {
  const Whole wide = across(shape.size),
              rim = std::max<Whole>(
                {EDGING::rim(reach.in), EDGING::rim(reach.out), 1});
  const Shape held = ::shaped(shape, false);
  const Wide side = Wide(::ACROSS * SIDE);
  Vector<Block> made;
  for (Whole tile = 0; tile < tiles(shape.size); ++tile) {
    if (tile % wide % ::ACROSS != 0 || tile / wide % ::ACROSS != 0) continue;
    const Cell from = corner(shape.size, tile);
    const Window window{from, {from.x + side, from.y + side}};
    if (!EDGE::even(held, ::grown(window, rim)))
      made.push_back({window, met(shape.size, window)});
  }
  return made;
}

auto PHOTO::TOOLS::EDGING::covers(
  const Cover &shape, const Block &block, const Reach &reach, Flag cut)
  -> Vector<Shade> {
  const Flag inner = cut || reach.in > 0.0f;
  Plane plane = ::widened(
    ::shaped(shape, inner), block.window, inner ? reach.in : reach.out);
  if (cut) {
    const Plane outer =
      ::widened(::shaped(shape, false), block.window, reach.out);
    for (Whole at = 0; at < plane.cells.size(); ++at)
      plane.cells[at] += outer.cells[at] - 1.0f;
  }
  Vector<Shade> made;
  for (const Whole tile : block.tiles)
    made.push_back(
      ::shaded(plane, block.window.from, corner(shape.size, tile), shape.size));
  return made;
}
