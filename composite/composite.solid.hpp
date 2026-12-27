// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>
#include <bit>
#include <cstdint>
#include <cstring>

#include "../picture.hpp"

namespace PHOTO::COMPOSITE {

inline auto solid(const PICTURE::Pixels &pixels) -> Flag {
  std::uint32_t all = ~std::uint32_t{0};
  std::array<std::uint32_t, PICTURE::SIDE> row;
  for (Whole y = 0; y < PICTURE::SIDE; ++y) {
    std::memcpy(row.data(), pixels.data() + y * PICTURE::SIDE, sizeof(row));
    for (const std::uint32_t one : row) all &= one;
  }
  return std::bit_cast<PICTURE::Colour>(all).alpha == PALETTE::WHOLE;
}

}  // namespace PHOTO::COMPOSITE
