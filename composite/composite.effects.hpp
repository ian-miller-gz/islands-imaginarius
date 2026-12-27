// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "composite.sheet.hpp"

namespace PHOTO::COMPOSITE::EFFECTS {

struct Made {
  Stack beneath;
  Stack within;
  PICTURE::Tile bare = nullptr;
  PICTURE::Shade shape = nullptr;
};

struct Source {
  PICTURE::Size size;
  Whole level = 0, reach = 0;
  Vector<PICTURE::Rule> effects;
  Vector<PICTURE::Tile> tiles;
  Vector<PICTURE::Shade> shades;
  PICTURE::Channel density = PALETTE::WHOLE, fill = PALETTE::WHOLE;
  Flag plain = true;
  auto operator==(const Source &) const -> Flag = default;
};

struct Kept {
  Whole layer = 0;
  Source source;
  Made made;
};

using Memory = Vector<Kept>;

auto styled(const PICTURE::Layer &layer) -> Flag;

auto reach(const PICTURE::Layer &layer, Whole level) -> Whole;

auto made(
  const PICTURE::Picture &picture, const PICTURE::Layer &layer, Whole tile,
  Memory *memory = nullptr) -> Made;

}  // namespace PHOTO::COMPOSITE::EFFECTS
