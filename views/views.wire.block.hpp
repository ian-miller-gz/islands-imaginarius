// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.wire.hpp"

namespace PHOTO::VIEWS::WIRE {

constexpr Whole BLOCK = 64;

struct View {
  Float left = 0.0f, top = 0.0f, scale = 1.0f;
  VIEWPORT::Window crop;
};

using Row = std::array<Float, 4>;

struct Lines {
  std::array<Row, BLOCK> ends{};
  std::array<Row, BLOCK> looks{};
};

struct Block {
  Lines lines;
  Whole count = 0;
  VIEWPORT::Window box;
};

auto blocks(const Vector<Piece> &pieces, const View &view) -> Vector<Block>;

}  // namespace PHOTO::VIEWS::WIRE
