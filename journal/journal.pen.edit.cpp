// SPDX-License-Identifier: AGPL-3.0-or-later
#include "journal.parts.hpp"

using namespace PHOTO::PICTURE;

void PHOTO::JOURNAL::PARTS::piece(
  Making &making, const Picture &before, const Picture &after) {
  static const Piece none;
  Bytes &out = making.out;
  BYTES::whole(out, Whole(after.piece != nullptr));
  if (!after.piece) return;
  const Piece &piece = *after.piece, &old = before.piece ? *before.piece : none;
  BYTES::whole(out, piece.layer);
  BYTES::integer(out, piece.x);
  BYTES::integer(out, piece.y);
  BYTES::whole(
    out, (piece.flipped ? FLIPPED : 0) | (piece.cover ? COVER : 0) |
           (piece.chosen ? CHOSEN : 0) | (piece.moved ? MOVED : 0));
  BYTES::whole(out, piece.quarters);
  BYTES::whole(out, piece.scale);
  table(making, old.tiles, piece.tiles);
  cover(making, old.mask, piece.mask);
  table(making, old.hole.tiles, piece.hole.tiles);
  cover(making, before.selection, piece.hole.selection);
}
