// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "composite.hpp"

namespace PHOTO::COMPOSITE {

enum Act { LAY, ADJUST, OPEN, SAVE, CLOSE };

struct Sheet {
  Act act = LAY;
  PICTURE::Tile tile = nullptr;
  PICTURE::Shade mask = nullptr;
  PICTURE::Channel density = PALETTE::WHOLE;
  PICTURE::Blend blend = PICTURE::NORMAL;
  Float weight = 1.0f;
  Flag atop = false;
  PICTURE::Rule rule = nullptr;
  auto operator==(const Sheet &) const -> Flag = default;
};

using Stack = Vector<Sheet>;

struct Buffer {
  Buffer() {}
  std::array<PICTURE::Strip, 16> strips;
  std::array<Flag, 16> saved{};
};

using Buffers = Vector<Buffer>;

auto stack(const PICTURE::Picture &picture, Whole tile, const Run &run = {})
  -> Stack;

void run(
  Buffers &buffers, const Sheet *first, const Sheet *last,
  PICTURE::Cell corner);

auto laid(const Stack &stack, PICTURE::Cell corner) -> PICTURE::Tile;

}  // namespace PHOTO::COMPOSITE
