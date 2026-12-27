// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "convert.inflate.internal.hpp"

namespace {
using namespace PHOTO::CONVERT::INFLATE;

constexpr Whole MARK = 4, BITS = 15, NONE = 0xffff;

auto reversed(Whole code, Whole bits) -> Whole {
  Whole made = 0;
  for (; bits > 0; --bits, code >>= 1) made = made << 1 | (code & 1);
  return made;
}

void quickened(Codes &codes, Whole one, Whole code, Whole bits) {
  if (bits > QUICK) return;
  for (Whole at = ::reversed(code, bits); at < codes.quick.size();
       at += Whole{1} << bits)
    codes.quick[at] = std::uint16_t(one << ::MARK | bits);
}

}  // namespace

auto PHOTO::CONVERT::INFLATE::coded(
  Codes &codes, const std::uint8_t *lengths, Whole count) -> Flag {
  codes = {};
  for (Whole one = 0; one < count; ++one) ++codes.counts[lengths[one]];
  codes.counts[0] = 0;
  std::array<Whole, LONGEST + 2> places{}, first{};
  Whole room = 1;
  for (Whole bits = 1; bits <= LONGEST; ++bits) {
    room = room << 1;
    if (codes.counts[bits] > room) return false;
    room -= codes.counts[bits];
    places[bits + 1] = places[bits] + codes.counts[bits];
    first[bits + 1] = (first[bits] + codes.counts[bits]) << 1;
  }
  for (Whole one = 0; one < count; ++one) {
    const Whole bits = lengths[one];
    if (bits == 0) continue;
    codes.symbols[places[bits]++] = std::uint16_t(one);
    ::quickened(codes, one, first[bits]++, bits);
  }
  return true;
}

auto PHOTO::CONVERT::INFLATE::symbol(Bits &bits, const Codes &codes) -> Whole {
  const Whole mark = codes.quick[bits.held & ((1 << QUICK) - 1)];
  if (mark != 0) {
    static_cast<void>(taken(bits, mark & ::BITS));
    return mark >> ::MARK;
  }
  Whole code = 0, first = 0, place = 0;
  for (Whole length = 1; length <= LONGEST; ++length) {
    code |= taken(bits, 1);
    const Whole count = codes.counts[length];
    if (code < first + count) return codes.symbols[place + code - first];
    place += count;
    first = (first + count) << 1;
    code <<= 1;
  }
  return ::NONE;
}
