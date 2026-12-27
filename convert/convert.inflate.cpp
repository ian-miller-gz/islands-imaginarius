// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "convert.inflate.internal.hpp"

namespace {
using namespace PHOTO::CONVERT::INFLATE;

constexpr Whole HEAD = 2, EIGHT = 8, ENDED = 256, FIRST = 257;
constexpr Whole LENGTHS = 29, WAYS = 30, SHORT = 0xffff;

constexpr std::uint16_t LONG[] = {3,  4,  5,  6,   7,   8,   9,   10,  11, 13,
                                  15, 17, 19, 23,  27,  31,  35,  43,  51, 59,
                                  67, 83, 99, 115, 131, 163, 195, 227, 258};
constexpr std::uint8_t LONGER[] = {0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 2, 2, 2,
                                   2, 3, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 0};
constexpr std::uint16_t FAR[] = {
  1,    2,    3,    4,    5,    7,    9,    13,    17,    25,
  33,   49,   65,   97,   129,  193,  257,  385,   513,   769,
  1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577};
constexpr std::uint8_t FARTHER[] = {0, 0, 0,  0,  1,  1,  2,  2,  3,  3,
                                    4, 4, 5,  5,  6,  6,  7,  7,  8,  8,
                                    9, 9, 10, 10, 11, 11, 12, 12, 13, 13};

auto plain(Bits &bits, Whole most, Vector<Byte> &out) -> Flag {
  static_cast<void>(taken(bits, bits.count % ::EIGHT));
  fill(bits);
  const Whole count = taken(bits, 16), other = taken(bits, 16);
  if ((count ^ other) != ::SHORT || count > most - out.size()) return false;
  for (Whole one = 0; one < count; ++one) {
    fill(bits);
    out.push_back(Byte(taken(bits, ::EIGHT)));
  }
  return bits.over * ::EIGHT <= bits.count;
}

auto again(
  Bits &bits, const Codes &ways, Whole mark, Whole most, Vector<Byte> &out)
  -> Flag {
  if (mark >= ::LENGTHS) return false;
  const Whole length = ::LONG[mark] + taken(bits, ::LONGER[mark]);
  fill(bits);
  const Whole way = symbol(bits, ways);
  if (way >= ::WAYS) return false;
  const Whole back = ::FAR[way] + taken(bits, ::FARTHER[way]);
  const Whole at = out.size();
  if (back > at || length > most - at) return false;
  out.resize(at + length);
  Byte *to = out.data() + at;
  for (Whole one = 0; one < length; ++one) to[one] = (to - back)[one];
  return true;
}

auto packed(Bits &bits, const Block &block, Whole most, Vector<Byte> &out)
  -> Flag {
  while (bits.over * ::EIGHT <= bits.count) {
    fill(bits);
    const Whole mark = symbol(bits, block.letters);
    if (mark == ::ENDED) return true;
    if (mark > ::ENDED) {
      if (!::again(bits, block.distances, mark - ::FIRST, most, out))
        return false;
      continue;
    }
    if (out.size() == most) return false;
    out.push_back(Byte(mark));
  }
  return false;
}

}  // namespace

auto PHOTO::CONVERT::inflated(
  const Byte *from, Whole count, Whole most, Vector<Byte> &out) -> Flag {
  if (count < ::HEAD || (std::uint8_t(from[0]) & 0xf) != ::EIGHT) return false;
  Bits bits{.at = from + ::HEAD, .end = from + count};
  out.reserve(std::min(most, count * ::EIGHT));
  Block block;
  for (Whole last = 0; last == 0;) {
    fill(bits);
    last = taken(bits, 1);
    const Whole kind = taken(bits, 2);
    const Flag made = kind == 0   ? ::plain(bits, most, out)
                      : kind == 1 ? ::packed(bits, fixed(), most, out)
                                  : kind == 2 && stated(bits, block) &&
                                      ::packed(bits, block, most, out);
    if (!made) return false;
  }
  return true;
}
