// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <ranges>

#include "../cartridge.hpp"
#include "../picture.hpp"
#include "composite.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto masked(const Layer &layer, Cell cell) -> Float {
  if (!layer.mask || !layer.facts.masked) return 1.0f;
  const Float bare = 1.0f - Float(coverage(*layer.mask, cell)) / 255.0f;
  return 1.0f - bare * Float(layer.facts.density) / 255.0f;
}

auto alpha(const Tile &tile, Cell cell) -> Float {
  if (!tile) return 0.0f;
  const Whole x = Whole(cell.x) % SIDE, y = Whole(cell.y) % SIDE;
  return Float((*tile)[y * SIDE + x].alpha) / 255.0f;
}

auto thinned(const Layer &layer, Cell cell) -> Float {
  return ::masked(layer, cell) * Float(layer.facts.opacity) / 255.0f;
}

auto solid(const Picture &picture, const Layer &layer, Cell cell) -> Float {
  const Whole tile = seat(picture.size, cell);
  Float held = ::alpha(COMPOSITE::own(picture, layer, tile), cell);
  for (const Layer *one = &layer; held > 0.0f;) {
    held *= ::thinned(*one, cell);
    if (const Whole base = TREE::base(picture, one->number); base != 0) {
      const auto [from, count] = TREE::span(picture, base);
      if (PICTURE::layer(picture, base).form != ADJUSTMENT)
        held = std::min(
          held, ::alpha(COMPOSITE::tile(picture, tile, {from, count}), cell));
    }
    if (one->facts.group == 0) break;
    one = &PICTURE::layer(picture, one->facts.group);
  }
  return held;
}

}  // namespace

auto PHOTO::COMPOSITE::under(const Picture &picture, Cell cell) -> Whole {
  if (seat(picture.size, cell) == NONE) return 0;
  for (const Layer &layer : std::views::reverse(picture.layers))
    if (TREE::shown(picture, layer) && ::solid(picture, layer, cell) > 0.5f)
      return layer.number;
  return 0;
}
