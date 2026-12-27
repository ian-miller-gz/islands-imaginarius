// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "picture.target.hpp"

#include <utility>

#include "../cartridge.hpp"
#include "picture.cover.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

constexpr Whole FULL = PALETTE::WHOLE;

auto grey(const Shade &shade, Size size, Whole tile) -> Tile {
  const Cells &all = cells(shade);
  auto made = std::make_shared<Pixels>();
  for (Whole at = 0; at < all.size(); ++at)
    (*made)[at] = {all[at], all[at], all[at], PALETTE::WHOLE};
  return cut(made, size, tile);
}

auto shaded(const Tile &tile) -> Shade {
  if (!tile) return nullptr;
  Cells made;
  for (Whole at = 0; at < made.size(); ++at) {
    const auto [red, green, blue, alpha] = (*tile)[at];
    const Whole light = (red * 77 + green * 150 + blue * 29 + 128) / 256;
    made[at] = Channel((light * alpha + ::FULL / 2) / ::FULL);
  }
  return shade(made);
}

auto faced(const Picture &picture) -> Selection {
  static const auto open = [](Size size) {
    return std::make_shared<const Cover>(Cover{size, PALETTE::WHOLE, nullptr});
  };
  if (picture.face == QUICK)
    return picture.selection ? picture.selection : open(picture.size);
  if (picture.face == BODY) return nullptr;
  const Selection &mask = layer(picture, picture.aimed).mask;
  return mask ? mask : open(picture.size);
}

}  // namespace

auto PHOTO::PICTURE::target(const Picture &picture, Whole tile) -> Tile {
  if (const Selection face = ::faced(picture))
    return ::grey(shade(*face, tile), picture.size, tile);
  return at(layer(picture, picture.aimed).tiles, tile);
}

auto PHOTO::PICTURE::weight(const Picture &picture, Whole tile) -> Shade {
  if (picture.face == QUICK || !picture.selection) return whole();
  return shade(*picture.selection, tile);
}

auto PHOTO::PICTURE::put(const Picture &picture, const Vector<Patch> &patches)
  -> Picture {
  Picture after = picture;
  const Whole found = place(picture, picture.aimed);
  if (found == NONE || patches.empty()) return after;
  Layer &layer = after.layers[found];
  const Selection face = ::faced(picture);
  if (!face) {
    layer.tiles = with(layer.tiles, patches);
    return after;
  }
  if (picture.face == MASK && !layer.mask) return after;
  Vector<Dab> dabs;
  for (const auto &[tile, laid] : patches)
    dabs.push_back({tile, ::shaded(laid)});
  auto made = std::make_shared<const Cover>(with(*face, dabs));
  (picture.face == QUICK ? after.selection : layer.mask) = std::move(made);
  return after;
}
