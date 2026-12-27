// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "convert.jpeg.block.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::CONVERT::JPEG;

constexpr std::array<std::uint8_t, CELLS> STEPS = {
  0,  1,  8,  16, 9,  2,  3,  10, 17, 24, 32, 25, 18, 11, 4,  5,
  12, 19, 26, 33, 40, 48, 41, 34, 27, 20, 13, 6,  7,  14, 21, 28,
  35, 42, 49, 56, 57, 50, 43, 36, 29, 22, 15, 23, 30, 37, 44, 51,
  58, 59, 52, 45, 38, 31, 39, 46, 53, 60, 61, 54, 47, 55, 62, 63};
constexpr Whole ZEROS = 16, WIDEST = 11;

auto longer(Walk &walk, const Table &table, Whole at, std::int16_t *to)
  -> Whole {
  const Whole code = symbol(walk.bits, table), wide = code & 0xF;
  walk.good = walk.good && code < CELLS * 4;
  if (wide == 0) return code >> 4 == ::ZEROS - 1 ? at + ::ZEROS : CELLS;
  at += code >> 4;
  const std::int32_t value = widened(taken(walk.bits, wide), wide);
  if (at >= CELLS) return at + 1;
  to[STEPS[at]] = std::int16_t(value);
  return at + 1;
}

}  // namespace

auto PHOTO::CONVERT::JPEG::step(Whole at) -> Whole { return STEPS[at]; }

void PHOTO::CONVERT::JPEG::whole(
  Walk &walk, const Table &first, const Table &rest, std::int32_t &last,
  std::int16_t *to) {
  Bits bits = walk.bits;
  fill(bits);
  const Whole wide = symbol(bits, first);
  walk.good = walk.good && wide <= ::WIDEST;
  if (!walk.good) return;
  last += widened(taken(bits, wide), wide);
  to[0] = std::int16_t(last);
  Whole at = 1;
  while (at < CELLS) {
    fill(bits);
    const Quick quick = rest.quick[peek(bits, PEEK)];
    if (quick.bits != 0) {
      drop(bits, quick.bits);
      at += quick.skipped;
      if (at < CELLS) to[STEPS[at]] = quick.value;
      ++at;
    } else {
      walk.bits = bits;
      at = ::longer(walk, rest, at, to);
      bits = walk.bits;
    }
  }
  walk.bits = bits;
}
