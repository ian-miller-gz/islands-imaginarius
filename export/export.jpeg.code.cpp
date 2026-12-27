// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <bit>
#include <cstdlib>

#include "export.jpeg.internal.hpp"

namespace {
using namespace PHOTO::EXPORT::JPEG;

constexpr Whole EIGHT = 8, STUFFED = 0xFF, RUN = 16, RUNS = 0xF0;

void byte(Vector<Byte> &bytes, Whole value) {
  bytes.push_back(std::bit_cast<Byte>(std::uint8_t(value)));
}

void number(Bits &bits, const Codes &codes, Whole zeros, std::int32_t value) {
  const Whole size = Whole(std::bit_width(unsigned(std::abs(value))));
  const Code code = codes[zeros * ::RUN + size];
  const Whole low = Whole(value < 0 ? value - 1 : value);
  lay(
    bits, Whole{code.value} << size | (low & ((Whole{1} << size) - 1)),
    code.bits + size);
}

}  // namespace

void PHOTO::EXPORT::JPEG::lay(Bits &bits, Whole value, Whole count) {
  bits.held = bits.held << count | value;
  bits.count += count;
  while (bits.count >= ::EIGHT) {
    bits.count -= ::EIGHT;
    const Whole next = bits.held >> bits.count & ::STUFFED;
    ::byte(bits.made, next);
    if (next == ::STUFFED) ::byte(bits.made, 0);
  }
}

void PHOTO::EXPORT::JPEG::close(Bits &bits) {
  const Whole free = (::EIGHT - bits.count) % ::EIGHT;
  lay(bits, (Whole{1} << free) - 1, free);
}

void PHOTO::EXPORT::JPEG::block(
  Bits &bits, const Cells &cells, Use use, std::int32_t &last) {
  ::number(bits, codes(use, true), 0, cells[0] - last);
  last = cells[0];
  const Codes &rest = codes(use, false);
  Whole zeros = 0;
  for (Whole step = 1; step < CELLS; ++step) {
    const std::int32_t value = cells[turned()[step]];
    if (value == 0) {
      ++zeros;
      continue;
    }
    for (; zeros >= ::RUN; zeros -= ::RUN)
      lay(bits, rest[::RUNS].value, rest[::RUNS].bits);
    ::number(bits, rest, zeros, value);
    zeros = 0;
  }
  if (zeros > 0) lay(bits, rest[0].value, rest[0].bits);
}
