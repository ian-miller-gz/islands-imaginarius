// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "convert.jpeg.block.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::CONVERT::JPEG;

constexpr Whole ZEROS = 15, WIDEST = 15;

auto ends(Bits &bits, Whole count) -> Whole {
  return (Whole{1} << count) + taken(bits, count);
}

void begun(Walk &walk, const Table &table, std::int16_t *to) {
  const auto &[planes, first, rest, count, from, last, high, low] = walk.scan;
  if (walk.ended > 0) return void(--walk.ended);
  for (Whole at = from; at <= last; ++at) {
    fill(walk.bits);
    const Whole code = symbol(walk.bits, table), wide = code & 0xF;
    walk.good = walk.good && code < CELLS * 4;
    if (wide == 0 && code >> 4 < ::ZEROS)
      return void(walk.ended = ::ends(walk.bits, code >> 4) - 1);
    at += code >> 4;
    if (wide == 0) continue;
    const std::int32_t value = widened(taken(walk.bits, wide), wide);
    if (at >= CELLS) return void(walk.good = false);
    to[step(at)] = std::int16_t(value * (1 << low));
  }
}

void finer(Walk &walk, std::int16_t &cell) {
  const auto part = std::int16_t(1 << walk.scan.low);
  fill(walk.bits);
  if (taken(walk.bits, 1) == 0 || (cell & part) != 0) return;
  cell = std::int16_t(cell + (cell > 0 ? part : -part));
}

auto skipped(
  Walk &walk, Whole at, Whole zeros, std::int32_t value, std::int16_t *to)
  -> Whole {
  for (; at <= walk.scan.to; ++at) {
    std::int16_t &cell = to[step(at)];
    if (cell != 0) {
      ::finer(walk, cell);
    } else if (zeros-- == 0) {
      cell = std::int16_t(value);
      return at + 1;
    }
  }
  return at;
}

void again(Walk &walk, const Table &table, std::int16_t *to) {
  const std::int32_t part = 1 << walk.scan.low;
  Whole at = walk.scan.from;
  while (walk.ended == 0 && at <= walk.scan.to) {
    fill(walk.bits);
    const Whole code = symbol(walk.bits, table), wide = code & 0xF;
    walk.good = walk.good && code < CELLS * 4 && wide <= 1;
    if (wide == 0 && code >> 4 < ::ZEROS) {
      walk.ended = ::ends(walk.bits, code >> 4);
      break;
    }
    const Flag above = wide != 0 && taken(walk.bits, 1) != 0;
    const std::int32_t value = wide == 0 ? 0 : above ? part : -part;
    at = ::skipped(walk, at, code >> 4, value, to);
  }
  if (walk.ended == 0) return;
  ::skipped(walk, at, CELLS, 0, to);
  --walk.ended;
}

}  // namespace

void PHOTO::CONVERT::JPEG::share(
  Walk &walk, Whole each, std::int32_t &last, std::int16_t *to) {
  const auto &[planes, first, rest, count, from, end, high, low] = walk.scan;
  const auto &tables = walk.frame.tables;
  fill(walk.bits);
  if (from > 0)
    return (high == 0 ? ::begun : ::again)(walk, tables[1][rest[each]], to);
  if (high > 0) {
    if (taken(walk.bits, 1) != 0) to[0] = std::int16_t(to[0] | 1 << low);
    return;
  }
  const Whole wide = symbol(walk.bits, tables[0][first[each]]);
  walk.good = walk.good && wide <= ::WIDEST;
  if (!walk.good) return;
  last += widened(taken(walk.bits, wide), wide);
  to[0] = std::int16_t(last * (1 << low));
}
