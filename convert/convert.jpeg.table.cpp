// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "convert.jpeg.bits.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::CONVERT::JPEG;

constexpr Whole LENGTHS = 16, SYMBOLS = 256;

void entered(Table &table, Whole code, Whole bits, std::uint8_t symbol) {
  const Whole open = PEEK - bits;
  for (Whole each = 0; each < Whole{1} << open; ++each)
    table.codes[(code << open) + each] =
      std::uint16_t(bits << 8 | Whole(symbol));
}

void quickened(Table &table) {
  for (Whole at = 0; at < table.codes.size(); ++at) {
    const Whole code = table.codes[at], bits = code >> 8;
    const Whole skipped = code >> 4 & 0xF, wide = code & 0xF;
    if (code == 0) continue;
    if ((code & 0xFF) == 0)
      table.quick[at] = {0, std::uint8_t(CELLS), std::uint8_t(bits)};
    if (wide == 0 || bits + wide > PEEK) continue;
    const Whole own = at >> (PEEK - bits - wide) & ((Whole{1} << wide) - 1);
    table.quick[at] = {
      std::int16_t(widened(own, wide)), std::uint8_t(skipped),
      std::uint8_t(bits + wide)};
  }
}

}  // namespace

auto PHOTO::CONVERT::JPEG::built(
  std::span<const std::uint8_t> listed, Table &table) -> Flag {
  table = {};
  Whole code = 0, place = 0;
  for (Whole bits = 1; bits <= ::LENGTHS; ++bits, code *= 2) {
    table.places[bits] = std::int32_t(place) - std::int32_t(code);
    for (Whole each = 0; each < Whole(listed[bits - 1]); ++each) {
      if (place >= ::SYMBOLS || ::LENGTHS + place >= listed.size())
        return false;
      const std::uint8_t symbol = listed[::LENGTHS + place];
      table.symbols[place++] = symbol;
      if (bits <= PEEK && code < Whole{1} << bits)
        ::entered(table, code, bits, symbol);
      ++code;
    }
    if (code > Whole{1} << bits) return false;
    table.ends[bits] = std::uint32_t(code << (::LENGTHS - bits));
  }
  ::quickened(table);
  return table.stands = true;
}
