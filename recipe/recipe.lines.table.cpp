// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>
#include <cmath>

#include "recipe.lines.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE::LINES;

auto spot(const Stem &stem, Integer at) -> Spot {
  return {
    stem.root.x + double(at) * stem.step.x,
    stem.root.y + double(at) * stem.step.y};
}

struct Chunk {
  Integer from = 0, to = 0;
};

struct Weave {
  const Way &way;
  const Extent &extent;
  Vector<Stem> stems;

  auto at(Integer line, Integer cell) const -> Spot {
    if (way.rays) return ::spot(stems[Whole(line)], extent.cell + cell);
    return ::spot(stems[Whole(cell)], extent.line + line);
  }

  auto window(const Chunk &chunk) const -> PICTURE::Window {
    const Spot first = at(0, chunk.from);
    Spot least = first, most = first;
    const auto reach = [&](const Spot &one) {
      least = {std::min(least.x, one.x), std::min(least.y, one.y)};
      most = {std::max(most.x, one.x), std::max(most.y, one.y)};
    };
    for (Integer line = 0; line < extent.lines; ++line)
      for (Integer cell = chunk.from; cell < chunk.to; ++cell)
        if (
          way.rays ? cell == chunk.from || cell + 1 == chunk.to
                   : line == 0 || line + 1 == extent.lines)
          reach(at(line, cell));
    return {
      {Integer(std::floor(least.x)), Integer(std::floor(least.y))},
      {Integer(std::floor(most.x)) + 2, Integer(std::floor(most.y)) + 2}};
  }
};

auto woven(const Way &way, Whole band, const Extent &extent) -> Weave {
  Weave made{way, extent, {}};
  const Integer from = way.rays ? extent.line : extent.cell;
  const Integer count = way.rays ? extent.lines : extent.cells;
  for (Integer at = 0; at < count; ++at)
    made.stems.push_back(way.stem(band, from + at));
  return made;
}

}  // namespace

auto PHOTO::RECIPE::LINES::sampled(const Field &field, const Spot &at)
  -> std::array<Float, 4> {
  const double left = std::floor(at.x), top = std::floor(at.y);
  const Float x = Float(at.x - left), y = Float(at.y - top);
  const auto &[from, to] = field.window;
  const Whole wide = Whole(to.x - from.x);
  const Whole one =
    Whole(Integer(top) - from.y) * wide + Whole(Integer(left) - from.x);
  const std::array<Float, 4> parts = {
    (1 - x) * (1 - y), x * (1 - y), (1 - x) * y, x * y};
  const auto mixed = [&](const Vector<Float> &cells) {
    const Float *near = cells.data() + one;
    return parts[0] * near[0] + parts[1] * near[1] + parts[2] * near[wide] +
           parts[3] * near[wide + 1];
  };
  return {
    mixed(field.red), mixed(field.green), mixed(field.blue),
    mixed(field.alpha)};
}

auto PHOTO::RECIPE::LINES::table(
  Reader &from, const Way &way, Whole band, const Extent &extent) -> Table {
  const Weave weave = ::woven(way, band, extent);
  const Integer row = extent.cells + 1;
  Table made{extent, Vector<Four>(Whole(extent.lines * row))};
  Field near;
  for (Integer cell = 0; cell < extent.cells; cell += STRIP) {
    const Chunk chunk{cell, std::min(cell + STRIP, extent.cells)};
    read(from, 0, weave.window(chunk), near);
    for (Integer line = 0; line < extent.lines; ++line)
      for (Integer at = chunk.from; at < chunk.to; ++at) {
        const auto colour = sampled(near, weave.at(line, at));
        const Whole here = Whole(line * row + at);
        for (Whole one = 0; one < 4; ++one)
          made.sums[here + 1][one] = made.sums[here][one] + colour[one];
      }
  }
  return made;
}
