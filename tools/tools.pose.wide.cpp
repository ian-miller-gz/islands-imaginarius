// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <memory>
#include <utility>

#include "../cartridge.hpp"
#include "tools.pose.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using namespace PHOTO::TOOLS::POSE;

auto apart(const Window &window, Cell by) -> Window {
  return {
    {window.from.x + by.x, window.from.y + by.y},
    {window.to.x + by.x, window.to.y + by.y}};
}

auto veil(const Layer &layer, Cell by) -> Window {
  const Integer w = Integer(layer.tiles.size.w);
  const Integer h = Integer(layer.tiles.size.h);
  const auto &[from, to] = ::apart(BEYOND::window(layer), by);
  return {
    {std::max(from.x, -w), std::max(from.y, -h)},
    {std::min(to.x, 2 * w), std::min(to.y, 2 * h)}};
}

auto reached(const Held &held, const Lie &lie) -> Window {
  const Size size = held.before.size;
  if (held.taking == OUTLINE) return window(size);
  Window all = lie.within;
  const Picture &rest = held.rest.pictures.front();
  for (const Whole number : held.layers) {
    const Layer &layer = PICTURE::layer(rest, number);
    if (lie.by && held.taking == Taking::LAYERS && !bodied(rest, layer))
      if (veiled(rest, layer))
        all = BEYOND::joined(all, ::veil(layer, *lie.by));
  }
  return BEYOND::room(all, size);
}

auto spread(const Held &held, const Window &all) -> Held {
  Held made = held;
  made.rest = {};
  Picture &rest = made.rest.pictures.front();
  rest = held.rest.pictures.front();
  rest.size = {Whole(all.to.x - all.from.x), Whole(all.to.y - all.from.y)};
  if (held.taking != OUTLINE) rest.selection = nullptr;
  for (Layer &layer : rest.layers)
    if (std::ranges::find(held.layers, layer.number) != held.layers.end())
      layer = BEYOND::wide(layer, all);
    else
      layer.tiles = {rest.size, nullptr}, layer.mask = nullptr;
  made.from = {held.from.x - all.from.x, held.from.y - all.from.y};
  return made;
}

void settled(Layer &layer) {
  if (layer.form == PIXEL || !layer.beyond) return;
  Beyond bare = *layer.beyond;
  bare.tiles.table = nullptr;
  layer.beyond =
    bare.mask ? std::make_shared<const Beyond>(std::move(bare)) : nullptr;
}

}  // namespace

auto PHOTO::TOOLS::POSE::whole(
  const Held &held, const Lie &lie, const WORK::Share &share) -> Picture {
  const Window all = ::reached(held, lie);
  Lie moved = lie;
  moved.within = ::apart(lie.within, {-all.from.x, -all.from.y});
  if (lie.way)
    moved.way = [way = lie.way, by = all.from](
                  Cell corner, Whole level, RESAMPLE::Places &places) {
      way({corner.x + by.x, corner.y + by.y}, level, places);
    };
  const Picture wide = laid(::spread(held, all), moved, 0, nullptr, share);
  Picture after = held.rest.pictures.front();
  for (const Whole number : held.layers) {
    Layer &layer = after.layers[place(after, number)];
    layer = BEYOND::narrow(PICTURE::layer(wide, number), all, after.size);
    ::settled(layer);
  }
  if (!wide.selection || held.taking == Taking::LAYERS) return after;
  after.selection = std::make_shared<const Cover>(
    shifted(*wide.selection, all.from.x, all.from.y, after.size));
  return after;
}
