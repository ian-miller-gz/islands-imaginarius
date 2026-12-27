// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>
#include <cstdint>
#include <span>

#include <common.hpp>

namespace PHOTO::CONVERT::JPEG {

constexpr Whole SIDE = 8, CELLS = SIDE * SIDE;

struct Quick {
  std::int16_t value = 0;
  std::uint8_t skipped = 0;
  std::uint8_t bits = 0;
};
constexpr Whole PEEK = 10;

struct Table {
  std::array<Quick, 1 << PEEK> quick;
  std::array<std::uint16_t, 1 << PEEK> codes;
  std::array<std::uint32_t, 18> ends{};
  std::array<std::int32_t, 17> places{};
  std::array<std::uint8_t, 256> symbols{};
  Flag stands = false;
};

auto built(std::span<const std::uint8_t> listed, Table &table) -> Flag;

}  // namespace PHOTO::CONVERT::JPEG
