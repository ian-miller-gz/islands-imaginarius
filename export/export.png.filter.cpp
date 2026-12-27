// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <bit>
#include <cstdlib>
#include <cstring>

#include "export.png.hpp"

namespace {
using namespace PHOTO;
using PICTURE::Colour;
using Cell = std::uint8_t;

constexpr Whole STEP = 64, FILTERS = 5;

struct Lines {
  Whole deep = 0, wide = 0;
  Vector<Cell> row, above;
};

auto lined(const Colour *from, Whole wide, const Lines &lines) -> Vector<Cell> {
  Vector<Cell> line(lines.deep + lines.wide);
  if (from == nullptr) return line;
  Cell *to = line.data() + lines.deep;
  for (Whole x = 0; x < wide; ++x, to += lines.deep) {
    const Colour colour = lines.deep == 4 ? EXPORT::plain(from[x]) : from[x];
    to[0] = colour.red;
    to[1] = colour.green;
    to[2] = colour.blue;
    if (lines.deep == 4) to[3] = colour.alpha;
  }
  return line;
}

auto nearest(int left, int above, int corner) -> int {
  const int across = std::abs(above - corner), down = std::abs(left - corner);
  const int both = std::abs(left + above - 2 * corner);
  const int other = down <= both ? above : corner;
  return across <= down && across <= both ? left : other;
}

template <typename Guess>
auto tried(const Lines &lines, Byte *to, Guess guess) -> Whole {
  Word sum = 0;
  for (Whole at = 0; at < lines.wide; at += ::STEP) {
    const Cell *left = lines.row.data() + at, *row = left + lines.deep;
    const Cell *corner = lines.above.data() + at, *above = corner + lines.deep;
    Cell made[::STEP];
    for (Whole x = 0; x < ::STEP; ++x)
      made[x] = Cell(row[x] - guess(left[x], above[x], corner[x]));
    for (const Cell each : made) sum += Word(std::abs(std::int8_t(each)));
    std::memcpy(to + at, made, ::STEP);
  }
  return sum;
}

auto tried(const Lines &lines, Whole filter, Byte *to) -> Whole {
  switch (filter) {
    case 0:
      return ::tried(lines, to, [](int, int, int) { return 0; });
    case 1:
      return ::tried(lines, to, [](int left, int, int) { return left; });
    case 2:
      return ::tried(lines, to, [](int, int above, int) { return above; });
    case 3:
      return ::tried(lines, to, [](int left, int above, int) {
        return (left + above) >> 1;
      });
    default:
      return ::tried(lines, to, ::nearest);
  }
}

}  // namespace

auto PHOTO::EXPORT::PNG::filtered(
  const Colour *row, const Colour *above, Whole wide, Flag clear)
  -> Vector<Byte> {
  Lines lines{.deep = Whole{clear ? 4U : 3U}};
  lines.wide = (wide * lines.deep + ::STEP - 1) / ::STEP * ::STEP;
  lines.row = ::lined(row, wide, lines);
  lines.above = ::lined(above, wide, lines);
  Vector<Byte> best, next(1 + lines.wide);
  Whole least = NONE;
  for (Whole filter = 0; filter < ::FILTERS; ++filter) {
    next.front() = Byte(filter);
    const Whole sum = ::tried(lines, filter, next.data() + 1);
    if (sum >= least) continue;
    least = sum;
    best.resize(next.size());
    best.swap(next);
  }
  best.resize(1 + wide * lines.deep);
  return best;
}
