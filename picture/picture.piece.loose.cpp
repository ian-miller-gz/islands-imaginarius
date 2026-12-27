// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>
#include <utility>

#include "../cartridge.hpp"
#include "picture.piece.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto full(const Cover &cover) -> Flag {
  for (Whole tile = 0; tile < tiles(cover.size); ++tile)
    if (PICTURE::shade(cover, tile) != whole()) return false;
  return true;
}

}  // namespace

auto PHOTO::PICTURE::PIECE::cornered(Piece piece) -> Piece {
  const auto [w, h] = size(piece);
  piece.x = Integer(w);
  piece.y = Integer(h);
  return piece;
}

auto PHOTO::PICTURE::PIECE::shape(const Piece &piece) -> Selection {
  if (plain(piece)) return piece.mask;
  const Size lying = size(piece);
  return std::make_shared<const Cover>(
    ::full(*piece.mask) ? Cover{lying, PALETTE::WHOLE, nullptr}
                        : mask(cornered(piece), lying));
}

auto PHOTO::PICTURE::PIECE::holds(const Piece &piece, Cell cell) -> Flag {
  const Cell from = corner(piece);
  const Size lying = size(piece);
  const Cell own{cell.x - from.x, cell.y - from.y};
  const Whole tile = seat(lying, own);
  if (tile == NONE) return false;
  const Shade held = shade(cornered(piece), lying, tile);
  return held && (*held)[Whole(own.y) % SIDE * SIDE + Whole(own.x) % SIDE] > 0;
}

auto PHOTO::PICTURE::PIECE::pasted(const Picture &picture, Piece piece)
  -> Edit {
  Picture after = back(picture).after;
  piece.layer = after.aimed;
  piece.hole = {layer(after, after.aimed).tiles, std::move(after.selection)};
  after.selection = nullptr;
  after.piece = std::make_shared<const Piece>(std::move(piece));
  return edit(PIECED, picture, std::move(after));
}

auto PHOTO::PICTURE::PIECE::dropped(const Picture &picture) -> Edit {
  Picture after = picture;
  after.piece = nullptr;
  return edit(PIECED, picture, std::move(after));
}
