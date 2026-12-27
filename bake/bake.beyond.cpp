// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "bake.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto spreads(const BAKE::Work &work) -> Flag {
  if (work.row == nullptr || work.gather || work.want.kept) return false;
  return work.row->use == RECIPE::ADJUST || work.row->use == RECIPE::SPREAD;
}

auto within(const Picture &wide, Whole tile, const Window &held) -> Flag {
  const auto [x, y] = corner(wide.size, tile);
  const Integer side = SIDE;
  return x >= held.from.x && y >= held.from.y && x + side <= held.to.x &&
         y + side <= held.to.y;
}

void trimmed(BAKE::Work &work, const Window &held) {
  for (BAKE::Block &block : work.blocks)
    std::erase_if(block.tiles, [&](Whole tile) {
      return ::within(work.before, tile, held);
    });
  std::erase_if(
    work.blocks, [](const BAKE::Block &block) { return block.tiles.empty(); });
  work.made.resize(work.blocks.size());
}

}  // namespace

auto PHOTO::BAKE::outer(const Work &work) -> std::shared_ptr<Work> {
  const Picture &before = work.before;
  const Layer &layer = PICTURE::layer(before, before.aimed);
  if (!layer.beyond || before.selection || before.face == QUICK) return nullptr;
  if (!::spreads(work)) return nullptr;
  const Window all = BEYOND::window(layer);
  Picture wide;
  wide.size = {Whole(all.to.x - all.from.x), Whole(all.to.y - all.from.y)};
  wide.layers = {BEYOND::wide(layer, all)};
  wide.aimed = layer.number;
  wide.face = before.face;
  const auto made = begin(wide, work.want);
  made->kernel = work.kernel;
  made->from = all.from;
  made->place = work.place;
  const Integer w = Integer(before.size.w), h = Integer(before.size.h);
  ::trimmed(
    *made, {{-all.from.x, -all.from.y}, {w - all.from.x, h - all.from.y}});
  return made;
}

auto PHOTO::BAKE::spread(Work &outer, Picture picture) -> Picture {
  const Picture wide = done(outer);
  Layer &layer = picture.layers[place(picture, picture.aimed)];
  const auto &[w, h] = wide.size;
  const auto &[x, y] = outer.from;
  layer.beyond = BEYOND::narrow(
                   wide.layers.front(),
                   {{x, y}, {x + Integer(w), y + Integer(h)}}, picture.size)
                   .beyond;
  return picture;
}
