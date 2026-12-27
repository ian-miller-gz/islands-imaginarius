// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <memory>
#include <utility>

#include "../cartridge.hpp"
#include "picture.beyond.internal.hpp"
#include "picture.frame.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto over(const Tile &one, const Tile &other) -> Tile {
  if (!one || !other) return one ? one : other;
  auto both = std::make_shared<Pixels>(*other);
  for (Whole at = 0; at < both->size(); ++at)
    if ((*one)[at].alpha != 0) (*both)[at] = (*one)[at];
  return both;
}

auto pixels(const Layer &layer, const Window &window) -> Tiles {
  const Tiles made{BEYOND::sized(window), nullptr};
  const Beyond *beyond = layer.beyond.get();
  const Flag bare = beyond == nullptr || !beyond->tiles.table;
  if (!layer.tiles.table && bare) return made;
  const Whole wide = across(made.size);
  Vector<Patch> patches;
  for (Whole tile = 0; tile < tiles(made.size); ++tile) {
    Tile laid = regathered(layer.tiles, window.from, wide, tile);
    if (!bare)
      laid = ::over(
        laid,
        regathered(
          beyond->tiles,
          {window.from.x - beyond->from.x, window.from.y - beyond->from.y},
          wide, tile));
    if (laid) patches.push_back({tile, cut(laid, made.size, tile)});
  }
  return with(made, patches);
}

}  // namespace

auto PHOTO::PICTURE::BEYOND::wide(
  const Layer &layer, const Window &window, Flag edged) -> Layer {
  if (
    !layer.beyond && window.from == Cell{} && sized(window) == layer.tiles.size)
    return layer;
  Layer made = layer;
  made.tiles = ::pixels(layer, window);
  if (layer.mask)
    made.mask = std::make_shared<const Cover>(
      spread(known(layer), BEYOND::window(layer).from, window, edged));
  made.beyond = nullptr;
  return made;
}

auto PHOTO::PICTURE::BEYOND::framed(
  const Layer &layer, Cell by, Size size, const Window &window) -> Layer {
  const auto apart = [&by](const Window &one, Integer way) {
    return Window{
      {one.from.x + way * by.x, one.from.y + way * by.y},
      {one.to.x + way * by.x, one.to.y + way * by.y}};
  };
  const Window kept = apart(window, -1);
  const Window all = room(apart(BEYOND::window(layer), -1), size);
  return cut(narrow(wide(layer, apart(all, 1)), all, size), kept);
}

auto PHOTO::PICTURE::BEYOND::cut(Layer layer, const Window &window) -> Layer {
  if (!layer.beyond) return layer;
  const Size size = layer.tiles.size;
  const Window all = BEYOND::window(layer);
  const Cell from{
    std::max(all.from.x, window.from.x), std::max(all.from.y, window.from.y)};
  const Cell to{
    std::min(all.to.x, window.to.x), std::min(all.to.y, window.to.y)};
  if (from == all.from && to == all.to) return layer;
  const Layer less = wide(layer, {from, to});
  layer.beyond =
    std::make_shared<const Beyond>(Beyond{from, less.tiles, less.mask});
  const Window held = room({from, to}, size);
  return narrow(wide(layer, held), held, size);
}

auto PHOTO::PICTURE::BEYOND::drawn(const Layer &layer) -> Window {
  Picture alone;
  const Window all = window(layer);
  alone.size = sized(all);
  alone.layers = {wide(layer, all)};
  FRAME::Frame frame;
  if (!FRAME::content(alone, frame)) return {};
  const Cell from{all.from.x + frame.x, all.from.y + frame.y};
  return {from, {from.x + Integer(frame.w), from.y + Integer(frame.h)}};
}
