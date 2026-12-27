// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "journal.taken.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto over(const Selection &selection, Size size) -> Flag {
  return !selection || selection->size == size;
}

auto lies(const Piece &piece, Size size) -> Flag {
  return piece.mask && piece.mask->size == piece.tiles.size &&
         piece.hole.tiles.size == size && ::over(piece.hole.selection, size);
}

auto framed(const PICTURE::Layer &layer) -> Flag {
  if (!layer.beyond) return true;
  const auto &[from, tiles, mask] = *layer.beyond;
  const PICTURE::Window all = PICTURE::BEYOND::window(layer);
  constexpr Integer side = PICTURE::SIDE;
  return ::over(mask, tiles.size) && from.x <= 0 && from.y <= 0 &&
         from.x % side == 0 && from.y % side == 0 &&
         all.to.x >= Integer(layer.tiles.size.w) &&
         all.to.y >= Integer(layer.tiles.size.h);
}

}  // namespace

auto PHOTO::JOURNAL::PARTS::agreed(const Picture &picture) -> Flag {
  const auto stands = [&picture](const Layer &layer) {
    return layer.number < picture.next && layer.tiles.size == picture.size &&
           ::over(layer.mask, picture.size) && ::framed(layer);
  };
  const auto lies = [&picture](const Saved &saved) {
    return ::over(saved.mask, picture.size);
  };
  return !picture.layers.empty() &&
         std::ranges::all_of(picture.layers, stands) &&
         std::ranges::all_of(picture.saved, lies) && TREE::agreed(picture) &&
         ::over(picture.selection, picture.size) &&
         (!picture.piece || ::lies(*picture.piece, picture.size));
}
