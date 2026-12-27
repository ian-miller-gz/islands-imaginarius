// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cstdint>

#include "export.jpeg.hpp"

namespace PHOTO::EXPORT::JPEG {

constexpr Whole SIDE = 8, CELLS = SIDE * SIDE;

struct Listed {
  std::array<std::uint8_t, 16> counts;
  Vector<std::uint8_t> symbols;
};

enum Use { LIGHT, TINT };

auto listed(Use use, Flag first) -> const Listed &;

struct Code {
  std::uint16_t value = 0;
  std::uint8_t bits = 0;
};
using Codes = std::array<Code, 256>;

auto codes(Use use, Flag first) -> const Codes &;

auto turned() -> const std::array<std::uint8_t, CELLS> &;

struct Planes {
  Whole wide = 0, tinted = 0;
  Vector<Float> light, blue, red;
};

auto planes(const PICTURE::Colour *from, Whole across, Whole rows, Flag halved)
  -> Planes;

using Cells = std::array<std::int32_t, CELLS>;

void cosine(
  const Float *from, Whole wide, const std::array<Float, CELLS> &shares,
  Cells &to);

struct Bits {
  Vector<Byte> made;
  std::uint64_t held = 0;
  Whole count = 0;
};

void lay(Bits &bits, Whole value, Whole count);

void close(Bits &bits);

void block(Bits &bits, const Cells &cells, Use use, std::int32_t &last);

}  // namespace PHOTO::EXPORT::JPEG
