// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <cstdint>

#include "../cartridge.hpp"

namespace PHOTO::PALETTE {

using Channel = std::uint8_t;

constexpr Channel WHOLE = 255;

constexpr Whole MOST = 256;
constexpr Whole LETTERS = 64;

struct Colour {
  Channel red = 0, green = 0, blue = 0, alpha = 0;
  auto operator==(const Colour &) const -> Flag = default;
};

struct Swatch {
  Channel red = 0, green = 0, blue = 0;
  String name;
  auto operator==(const Swatch &) const -> Flag = default;
};

struct Palette {
  String name;
  Vector<Swatch> swatches;
  auto operator==(const Palette &) const -> Flag = default;
};

}  // namespace PHOTO::PALETTE
