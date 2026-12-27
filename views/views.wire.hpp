// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>

#include "../path.hpp"
#include "../viewport.hpp"

namespace PHOTO::VIEWS::WIRE {

enum Ink { DARK, LIGHT, ACCENT, WASH };

struct Piece {
  VIEWPORT::Point from, to;
  Float wide = 1.0f;
  Ink ink = LIGHT;
  Flag thick = false;
};

void show(Whole document, STRING::Hot whose, Vector<Piece> pieces);

using Corners = std::array<VIEWPORT::Point, 4>;

void veil(Whole document, STRING::Hot whose, const Corners &corners);

void hide(STRING::Hot whose);

void close();

void line(Vector<Piece> &pieces, const PATH::Flat &flat, Float scale);

void handle(Vector<Piece> &pieces, VIEWPORT::Point at, Flag chosen);

}  // namespace PHOTO::VIEWS::WIRE
