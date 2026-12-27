// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <bit>
#include <cstdint>
#include <optional>

#include "type.kern.hpp"
#include "type.tables.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::FONTS;
using TABLES::two;

constexpr Whole ADVANCE = 4;

auto advanced(const Vector<Byte> &bytes, Whole at, Whole form) -> Integer {
  if ((form & ::ADVANCE) == 0) return 0;
  const Whole before = Whole(std::popcount(form & (::ADVANCE - 1)));
  return std::int16_t(two(bytes, at + 2 * before));
}

auto spaced(const Vector<Byte> &bytes, Whole table, Whole from, Whole to)
  -> std::optional<Integer> {
  const Whole place = KERN::covered(bytes, table + two(bytes, table + 2), from);
  if (place == NONE) return {};
  const Whole one = two(bytes, table + 4), other = two(bytes, table + 6);
  const Whole wide = 2 * Whole(std::popcount(one) + std::popcount(other));
  if (two(bytes, table) == 2) {
    const Whole row = KERN::grouped(bytes, table + two(bytes, table + 8), from);
    const Whole seat = KERN::grouped(bytes, table + two(bytes, table + 10), to);
    const Whole place = row * two(bytes, table + 14) + seat;
    return ::advanced(bytes, table + 16 + place * wide, one);
  }
  const Whole set = table + two(bytes, table + 10 + 2 * place);
  Whole least = 0, most = two(bytes, set);
  while (least < most) {
    const Whole middle = (least + most) / 2;
    const Whole at = set + 2 + middle * (wide + 2), met = two(bytes, at);
    if (met == to) return ::advanced(bytes, at + 2, one);
    if (to < met)
      most = middle;
    else
      least = middle + 1;
  }
  return {};
}

}  // namespace

auto PHOTO::FONTS::KERN::between(
  const Vector<Byte> &bytes, const Lookups &lookups, Whole from, Whole to)
  -> Integer {
  Integer sum = 0;
  for (const Vector<Whole> &tables : lookups)
    for (const Whole table : tables)
      if (const auto far = ::spaced(bytes, table, from, to)) {
        sum += *far;
        break;
      }
  return sum;
}
