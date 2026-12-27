// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "type.kern.hpp"
#include "type.tables.hpp"

namespace {
using namespace PHOTO;
using PHOTO::FONTS::TABLES::four;
using PHOTO::FONTS::TABLES::two;

constexpr Whole FEATURE = 0x6B65726E;
constexpr Whole PAIR = 2, FAR = 9;

auto named(const Vector<Byte> &bytes, Whole table) -> Vector<Whole> {
  const Whole features = table + two(bytes, table + 6);
  Vector<Whole> numbers;
  for (Whole one = 0; one < two(bytes, features); ++one) {
    const Whole at = features + 2 + 6 * one;
    if (four(bytes, at) != ::FEATURE) continue;
    const Whole feature = features + two(bytes, at + 4);
    for (Whole each = 0; each < two(bytes, feature + 2); ++each)
      numbers.push_back(two(bytes, feature + 4 + 2 * each));
  }
  std::ranges::sort(numbers);
  numbers.erase(std::ranges::unique(numbers).begin(), numbers.end());
  return numbers;
}

auto pairs(const Vector<Byte> &bytes, Whole lookup) -> Vector<Whole> {
  const Whole kind = two(bytes, lookup);
  Vector<Whole> tables;
  for (Whole one = 0; one < two(bytes, lookup + 4); ++one) {
    const Whole at = lookup + two(bytes, lookup + 6 + 2 * one);
    if (kind == ::PAIR) tables.push_back(at);
    if (kind == ::FAR && two(bytes, at + 2) == ::PAIR)
      tables.push_back(at + four(bytes, at + 4));
  }
  return tables;
}

}  // namespace

auto PHOTO::FONTS::KERN::lookups(const Vector<Byte> &bytes, Whole table)
  -> Lookups {
  if (table == 0) return {};
  const Whole list = table + two(bytes, table + 8);
  Lookups all;
  for (const Whole number : ::named(bytes, table)) {
    const Whole lookup = list + two(bytes, list + 2 + 2 * number);
    Vector<Whole> tables = ::pairs(bytes, lookup);
    if (!tables.empty()) all.push_back(std::move(tables));
  }
  return all;
}
