// SPDX-License-Identifier: AGPL-3.0-or-later
#include "composite.join.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto widened(const Picture &joined, const Window &all) -> Picture {
  Picture wide = joined;
  wide.size = {Whole(all.to.x - all.from.x), Whole(all.to.y - all.from.y)};
  wide.selection = nullptr;
  for (Layer &layer : wide.layers) layer = BEYOND::wide(layer, all);
  return wide;
}

}  // namespace

auto PHOTO::COMPOSITE::JOIN::spread(const Work &work, const WORK::Share &share)
  -> std::shared_ptr<const Beyond> {
  const Size size = work.before.size;
  if (work.answer.way != INTO) return nullptr;
  Window all = window(size);
  for (const Layer &layer : work.joined.layers)
    if (layer.beyond) all = BEYOND::joined(all, BEYOND::window(layer));
  if (all.from == Cell{} && all.to == window(size).to) return nullptr;
  const Picture wide = ::widened(work.joined, all);
  Vector<Patch> patches(tiles(wide.size));
  if (!share(patches.size(), [&](Whole tile) {
        patches[tile] = {tile, COMPOSITE::tile(wide, tile)};
        return true;
      }))
    return nullptr;
  Layer made;
  made.tiles = with({wide.size, nullptr}, patches);
  return BEYOND::narrow(std::move(made), all, size).beyond;
}
