// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <utility>

#include "tools.clip.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using TOOLS::CLIP::Clip;

auto home(const Clip &clip, Cell at, Size size) -> Flag {
  return at == Cell{} && clip.size == size;
}

auto laid(const Clip &clip, Cell at, Size size) -> Tiles {
  if (::home(clip, at, size)) return clip.tiles;
  const Integer w = Integer(clip.size.w), h = Integer(clip.size.h);
  Vector<Patch> patches;
  for (const Whole tile : met(size, {at, {at.x + w, at.y + h}})) {
    const Tile made =
      regathered(clip.tiles, {-at.x, -at.y}, across(size), tile);
    if (made) patches.push_back({tile, cut(made, size, tile)});
  }
  return with({size, nullptr}, patches);
}

auto spread(Layer layer, const Clip &clip, Cell at, Size size) -> Layer {
  const Integer w = Integer(clip.size.w), h = Integer(clip.size.h);
  const Window all = BEYOND::room({at, {at.x + w, at.y + h}}, size);
  const Size wide{Whole(all.to.x - all.from.x), Whole(all.to.y - all.from.y)};
  layer.tiles = ::laid(clip, {at.x - all.from.x, at.y - all.from.y}, wide);
  return BEYOND::narrow(std::move(layer), all, size);
}

}  // namespace

auto PHOTO::TOOLS::CLIP::taken(const Layer &layer) -> Clip {
  const auto [from, to] = BEYOND::window(layer);
  const Size size{Whole(to.x - from.x), Whole(to.y - from.y)};
  return {
    .tiles = BEYOND::wide(layer, {from, to}).tiles,
    .mask = std::make_shared<const Cover>(Cover{size, PALETTE::WHOLE, nullptr}),
    .from = from,
    .size = size,
    .whole = true,
    .facts = layer.facts};
}

auto PHOTO::TOOLS::CLIP::layered(
  const Clip &clip, Cell at, const Picture &picture) -> Layer {
  Layer made = STACK::blank(picture);
  if (clip.whole) {
    made.facts = clip.facts;
    made.facts.name = STACK::named(picture, clip.facts.name);
    made.facts.locked = made.facts.clipped = false;
    made.facts.group = 0;
    if (made.facts.blend == PASS) made.facts.blend = NORMAL;
  }
  return ::spread(std::move(made), clip, at, picture.size);
}
