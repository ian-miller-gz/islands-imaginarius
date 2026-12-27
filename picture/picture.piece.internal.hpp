// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "picture.piece.hpp"

namespace PHOTO::PICTURE::PIECE {

auto plain(const Piece &piece) -> Flag;

auto shade(const Piece &piece, Size picture, Whole tile) -> Shade;

auto colours(const Piece &piece, Size picture, Whole tile) -> Tile;

}  // namespace PHOTO::PICTURE::PIECE
