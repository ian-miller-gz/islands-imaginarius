// SPDX-License-Identifier: AGPL-3.0-or-later
#include "composite.seen.hpp"

#include <memory>
#include <utility>

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;
using COMPOSITE::SEEN::Kept;

constexpr Colour BLACK = {0, 0, 0, 255}, WHITE = {255, 255, 255, 255};

auto inverted(const Shade &shade) -> Shade {
  if (!shade) return whole();
  if (shade == whole()) return nullptr;
  Cells made;
  for (Whole at = 0; at < made.size(); ++at)
    made[at] = Channel(PALETTE::WHOLE - (*shade)[at]);
  return PICTURE::shade(made);
}

void rested(const Selection &cover, Kept &kept) {
  if (kept.source == cover) return;
  const Selection before = std::exchange(kept.source, cover);
  const Channel rest = Channel(PALETTE::WHOLE - cover->rest);
  const Flag near =
    before && before->size == cover->size && before->rest == cover->rest;
  const Cover from = near ? *kept.rest : Cover{cover->size, rest, nullptr};
  const Cover plain{cover->size, cover->rest, nullptr};
  Vector<Dab> dabs;
  for (Whole tile = 0; tile < tiles(cover->size); ++tile) {
    const Shade now = shade(*cover, tile);
    if (now != shade(near ? *before : plain, tile))
      dabs.push_back({tile, ::inverted(now)});
  }
  kept.rest = std::make_shared<const Cover>(with(from, dabs));
}

void sized(Tiles &tiles, Size size, Colour colour) {
  if (tiles.size != size || !tiles.table) tiles = filled(size, colour);
}

auto layer(Whole number, const Tiles &tiles, Selection mask) -> Layer {
  Layer made{.number = number, .tiles = tiles};
  made.mask = std::move(mask);
  return made;
}

}  // namespace

auto PHOTO::COMPOSITE::SEEN::grey(
  const Picture &picture, const Selection &cover, Kept &kept) -> Picture {
  ::sized(kept.black, picture.size, ::BLACK);
  ::sized(kept.white, picture.size, ::WHITE);
  Picture made;
  made.size = picture.size;
  made.level = picture.level;
  made.layers = {
    ::layer(1, kept.black, nullptr), ::layer(2, kept.white, cover)};
  made.aimed = 2;
  made.next = 3;
  return made;
}

auto PHOTO::COMPOSITE::SEEN::film(
  const Picture &picture, const Selection &cover, Colour colour, Kept &kept)
  -> Picture {
  const Colour opaque{colour.red, colour.green, colour.blue, PALETTE::WHOLE};
  if (kept.colour != colour) kept.tint = {};
  kept.colour = colour;
  ::sized(kept.tint, picture.size, opaque);
  ::rested(cover, kept);
  Picture made = picture;
  made.layers.push_back(::layer(picture.next, kept.tint, kept.rest));
  made.layers.back().facts.opacity = colour.alpha;
  return made;
}
