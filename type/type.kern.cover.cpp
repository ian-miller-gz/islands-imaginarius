// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include "type.kern.hpp"
#include "type.tables.hpp"

namespace {
using namespace PHOTO;
using PHOTO::FONTS::TABLES::two;

constexpr Whole RANGE = 6;

auto ranged(const Vector<Byte> &bytes, Whole ranges, Whole count, Whole glyph)
  -> Whole {
  Whole from = 0, to = count;
  while (from < to) {
    const Whole middle = (from + to) / 2, at = ranges + middle * ::RANGE;
    if (glyph < two(bytes, at))
      to = middle;
    else if (glyph > two(bytes, at + 2))
      from = middle + 1;
    else
      return at;
  }
  return NONE;
}

}  // namespace

auto PHOTO::FONTS::KERN::covered(
  const Vector<Byte> &bytes, Whole table, Whole glyph) -> Whole {
  const Whole form = two(bytes, table), count = two(bytes, table + 2);
  if (form == 2) {
    const Whole at = ::ranged(bytes, table + 4, count, glyph);
    if (at == NONE) return NONE;
    return two(bytes, at + 4) + glyph - two(bytes, at);
  }
  Whole from = 0, to = form == 1 ? count : 0;
  while (from < to) {
    const Whole middle = (from + to) / 2;
    const Whole met = two(bytes, table + 4 + 2 * middle);
    if (met == glyph) return middle;
    if (glyph < met)
      to = middle;
    else
      from = middle + 1;
  }
  return NONE;
}

auto PHOTO::FONTS::KERN::grouped(
  const Vector<Byte> &bytes, Whole table, Whole glyph) -> Whole {
  const Whole form = two(bytes, table), first = two(bytes, table + 2);
  if (form == 1) {
    const Whole count = two(bytes, table + 4);
    if (glyph < first || glyph >= first + count) return 0;
    return two(bytes, table + 6 + 2 * (glyph - first));
  }
  const Whole at = ::ranged(bytes, table + 4, form == 2 ? first : 0, glyph);
  return at == NONE ? 0 : two(bytes, at + 4);
}
