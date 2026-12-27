// SPDX-License-Identifier: AGPL-3.0-or-later
#include "picture.piece.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::PICTURE;

auto opaque() -> const Tile & {
  static const Tile made = tile(Colour{0, 0, 0, PALETTE::WHOLE});
  return made;
}

auto held(const Shade &shade) -> Rows {
  if (shade == whole()) return FULL;
  Rows rows{};
  for (Whole at = 0; at < shade->size(); ++at)
    rows[at / SIDE] |= Row((*shade)[at] > 0) << at % SIDE;
  return rows;
}

}  // namespace

auto PHOTO::PICTURE::PIECE::size(const Piece &piece) -> Size {
  const Size taken = piece.mask->size;
  const Size turned = piece.quarters % 2 == 0 ? taken : Size{taken.h, taken.w};
  return {turned.w * piece.scale, turned.h * piece.scale};
}

auto PHOTO::PICTURE::PIECE::corner(const Piece &piece) -> Cell {
  const Size lying = size(piece);
  return {
    floored(piece.x - Integer(lying.w), 2),
    floored(piece.y - Integer(lying.h), 2)};
}

auto PHOTO::PICTURE::PIECE::plain(const Piece &piece) -> Flag {
  return !piece.flipped && piece.quarters == 0 && piece.scale == 1;
}

auto PHOTO::PICTURE::PIECE::mask(const Piece &piece, Size picture) -> Cover {
  const Cell from = corner(piece);
  if (plain(piece) && piece.mask->rest == 0)
    return shifted(*piece.mask, from.x, from.y, picture);
  Vector<Dab> dabs;
  for (const Whole tile : reached(piece, picture))
    dabs.push_back({tile, shade(piece, picture, tile)});
  return with(Cover{picture}, dabs);
}

auto PHOTO::PICTURE::PIECE::reached(const Piece &piece, Size picture)
  -> Vector<Whole> {
  const Cell from = corner(piece);
  const Size lying = size(piece);
  return met(
    picture, {from, {from.x + Integer(lying.w), from.y + Integer(lying.h)}});
}

auto PHOTO::PICTURE::PIECE::laid(
  const Tile &under, const Piece &piece, Size picture, Whole tile) -> Tile {
  const Shade mine = shade(piece, picture, tile);
  if (!mine) return under;
  const Tile top = cut(colours(piece, picture, tile), picture, tile);
  const Tile base = piece.cover ? lay(under, mine, ::opaque(), true) : under;
  if (!base && mine == whole()) return top;
  return lay(base, ::held(mine), top, false);
}
