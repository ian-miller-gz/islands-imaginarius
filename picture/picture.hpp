// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "picture.layer.hpp"

namespace PHOTO::PICTURE {

struct Hole {
  Tiles tiles;
  Selection selection;
};

struct Piece {
  Tiles tiles;
  Selection mask;
  Whole layer = 0;
  Integer x = 0, y = 0;
  Flag flipped = false;
  Whole quarters = 0, scale = 1;
  Flag cover = false;
  Flag chosen = true;
  Flag moved = false;
  Hole hole;
};

struct Guide {
  Flag upright = false;
  Float at = 0;
  auto operator==(const Guide &) const -> Flag = default;
};

struct Saved {
  String name;
  Selection mask;
};

struct Picture {
  Size size;
  Lattice cell;
  Vector<Layer> layers;
  Whole aimed = 1;
  Whole next = 2;
  Selection selection;
  std::shared_ptr<const Piece> piece;
  PALETTE::Palette palette;
  Vector<Whole> chosen;
  Face face = BODY;
  Vector<Guide> guides;
  Vector<Saved> saved;
  Float dots = 72.0f;
  Whole level = 0;
};

auto create(Size size) -> Picture;

auto place(const Picture &picture, Whole layer) -> Whole;

auto layer(const Picture &picture, Whole layer) -> const Layer &;

struct Bar {
  Whole layer = NONE;
  Flag hidden = false, locked = false;
  Flag made = false;
};

auto barred(const Picture &picture, Whole layer) -> Bar;

}  // namespace PHOTO::PICTURE
