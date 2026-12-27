// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "convert.inflate.internal.hpp"

namespace {
using namespace PHOTO::CONVERT::INFLATE;

constexpr Whole LETTERS = 257, WAYS = 1, ORDERED = 4;
constexpr Whole LONG = 286, FAR = 30, ALL = 288, AWAY = 32;
constexpr std::uint8_t ORDER[] = {16, 17, 18, 0, 8,  7, 9,  6, 10, 5,
                                  11, 4,  12, 3, 13, 2, 14, 1, 15};

auto run(Bits &bits, Whole mark, std::uint8_t *lengths, Whole &at, Whole all)
  -> Flag {
  if (mark < 16) return lengths[at++] = std::uint8_t(mark), true;
  if (mark > 18 || (mark == 16 && at == 0)) return false;
  const std::uint8_t value = mark == 16 ? lengths[at - 1] : 0;
  const Whole count = mark == 16   ? 3 + taken(bits, 2)
                      : mark == 17 ? 3 + taken(bits, 3)
                                   : 11 + taken(bits, 7);
  if (count > all - at) return false;
  std::fill_n(lengths + at, count, value);
  at += count;
  return true;
}

}  // namespace

auto PHOTO::CONVERT::INFLATE::fixed() -> const Block & {
  static const Block block = [] {
    std::array<std::uint8_t, ::ALL> lengths;
    lengths.fill(8);
    std::fill(lengths.begin() + 144, lengths.begin() + 256, 9);
    std::fill(lengths.begin() + 256, lengths.begin() + 280, 7);
    Block made;
    static_cast<void>(coded(made.letters, lengths.data(), lengths.size()));
    lengths.fill(5);
    static_cast<void>(coded(made.distances, lengths.data(), ::AWAY));
    return made;
  }();
  return block;
}

auto PHOTO::CONVERT::INFLATE::stated(Bits &bits, Block &block) -> Flag {
  fill(bits);
  const Whole letters = ::LETTERS + taken(bits, 5);
  const Whole ways = ::WAYS + taken(bits, 5),
              order = ::ORDERED + taken(bits, 4);
  if (letters > ::LONG || ways > ::FAR) return false;
  std::array<std::uint8_t, ::LONG + ::FAR> lengths{};
  for (Whole one = 0; one < order; ++one) {
    fill(bits);
    lengths[::ORDER[one]] = std::uint8_t(taken(bits, 3));
  }
  Codes codes;
  if (!coded(codes, lengths.data(), std::size(::ORDER))) return false;
  lengths = {};
  for (Whole at = 0; at < letters + ways;) {
    fill(bits);
    if (!::run(bits, symbol(bits, codes), lengths.data(), at, letters + ways))
      return false;
  }
  return coded(block.letters, lengths.data(), letters) &&
         coded(block.distances, lengths.data() + letters, ways);
}
