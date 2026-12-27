// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <array>
#include <cstdint>

#include "convert.inflate.hpp"

namespace PHOTO::CONVERT::INFLATE {

struct Bits {
  const Byte *at = nullptr, *end = nullptr;
  std::uint64_t held = 0;
  Whole count = 0, over = 0;
};

constexpr Whole LONGEST = 15, QUICK = 10;

struct Codes {
  std::array<std::uint16_t, 1 << QUICK> quick{};
  std::array<std::uint16_t, LONGEST + 1> counts{};
  std::array<std::uint16_t, 288> symbols{};
};

inline void fill(Bits &bits) {
  constexpr Whole ROOM = 56, EIGHT = 8;
  while (bits.count <= ROOM) {
    std::uint64_t byte = 0;
    if (bits.at < bits.end)
      byte = std::uint8_t(*bits.at++);
    else
      ++bits.over;
    bits.held |= byte << bits.count;
    bits.count += EIGHT;
  }
}

inline auto taken(Bits &bits, Whole count) -> Whole {
  const Whole value = bits.held & ((std::uint64_t{1} << count) - 1);
  bits.held >>= count;
  bits.count -= count;
  return value;
}

auto coded(Codes &codes, const std::uint8_t *lengths, Whole count) -> Flag;

auto symbol(Bits &bits, const Codes &codes) -> Whole;

struct Block {
  Codes letters, distances;
};
auto fixed() -> const Block &;
auto stated(Bits &bits, Block &block) -> Flag;

}  // namespace PHOTO::CONVERT::INFLATE
