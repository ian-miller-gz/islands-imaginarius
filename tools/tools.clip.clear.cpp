// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "tools.clip.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto less(const Tiles &tiles, const Cover &cover) -> Tiles {
  static const Tile opaque = tile(Colour{0, 0, 0, PALETTE::WHOLE});
  Vector<Patch> patches;
  for (const Whole tile : met(tiles.size, box(cover))) {
    const Shade by = shade(cover, tile);
    const Tile &held = at(tiles, tile);
    if (!by || !held) continue;
    patches.push_back(
      {tile, by == whole() ? nullptr : lay(held, by, opaque, true)});
  }
  return patches.empty() ? tiles : with(tiles, patches);
}

}  // namespace

auto PHOTO::TOOLS::CLIP::cleared(const Picture &picture) -> Edit {
  if (picture.piece) return PIECE::dropped(picture);
  Picture after = picture;
  if (picture.selection && picture.face != QUICK) {
    Tiles &tiles = after.layers[place(picture, picture.aimed)].tiles;
    tiles = ::less(tiles, *picture.selection);
  }
  return edit(LAID, picture, std::move(after));
}
