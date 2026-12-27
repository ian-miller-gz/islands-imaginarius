// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <bit>
#include <cstring>

#include "convert.jpeg.internal.hpp"

namespace PHOTO::CONVERT::JPEG {

struct Bits {
  const std::uint8_t *at = nullptr, *end = nullptr;
  std::uint64_t held = 0;
  int count = 0, past = 0;
};

inline void slowly(Bits &bits) {
  while (bits.count <= 56) {
    std::uint64_t one = 0;
    const Flag ends = bits.at >= bits.end;
    const Flag full = !ends && *bits.at == 0xFF;
    const Flag marked = full && (bits.at + 1 >= bits.end || bits.at[1] != 0);
    if (ends || marked) {
      bits.past += 8;
    } else {
      one = *bits.at;
      bits.at += full ? 2 : 1;
    }
    bits.held |= one << (56 - bits.count);
    bits.count += 8;
  }
}

inline void fill(Bits &bits) {
  if (bits.count > 48) return;
  std::uint64_t word = 0;
  if (bits.end - bits.at < 8) return slowly(bits);
  std::memcpy(&word, bits.at, 8);
  constexpr std::uint64_t ONES = 0x0101010101010101, HIGH = ONES << 7;
  if (((~word - ONES) & word & HIGH) != 0) return slowly(bits);
  if constexpr (std::endian::native == std::endian::little)
    word = std::byteswap(word);
  const int bytes = (64 - bits.count) / 8;
  const std::uint64_t kept = bytes == 8 ? word : word >> (64 - 8 * bytes);
  bits.held |= kept << (64 - bits.count - 8 * bytes);
  bits.at += bytes;
  bits.count += 8 * bytes;
}

inline auto peek(const Bits &bits, Whole count) -> Whole {
  return bits.held >> (64 - count);
}

inline void drop(Bits &bits, Whole count) {
  bits.held <<= count;
  bits.count -= int(count);
}

inline auto taken(Bits &bits, Whole count) -> Whole {
  if (count == 0) return 0;
  const Whole made = peek(bits, count);
  drop(bits, count);
  return made;
}

inline auto widened(Whole value, Whole count) -> std::int32_t {
  if (count == 0) return 0;
  const auto one = std::int32_t(value);
  return value >> (count - 1) != 0 ? one : one - (1 << count) + 1;
}

inline auto symbol(Bits &bits, const Table &table) -> Whole {
  if (const std::uint16_t code = table.codes[peek(bits, PEEK)]; code != 0) {
    drop(bits, code >> 8);
    return code & 0xFF;
  }
  const auto next = std::uint32_t(peek(bits, 16));
  Whole count = PEEK + 1;
  while (count <= 16 && next >= table.ends[count]) ++count;
  if (count > 16) return CELLS * 4;
  const auto place = std::int32_t(next >> (16 - count)) + table.places[count];
  drop(bits, count);
  return table.symbols[Whole(place) & 0xFF];
}

}  // namespace PHOTO::CONVERT::JPEG
