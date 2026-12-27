// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../views.wire.lay.hpp"
#include "rulers.hpp"

namespace PHOTO::VIEWS::RULERS {

struct Ruler {
  Flag upright = false;
  Float along = 0.0f, across = 0.0f, length = 0.0f, deep = 0.0f;
  Float from = 0.0f, scale = 1.0f;
  Float unit = 1.0f;
};

auto placed(const Ruler &ruler, Float along, Float across) -> VIEWPORT::Point;

auto mark(const Ruler &ruler, Float at, Float deep, WIRE::Ink ink)
  -> WIRE::Piece;

auto inks() -> WIRE::Colours;

auto pieces(const Ruler &ruler, const Vector<PHOTO::RULER::Tick> &ticks)
  -> Vector<WIRE::Piece>;

}  // namespace PHOTO::VIEWS::RULERS
