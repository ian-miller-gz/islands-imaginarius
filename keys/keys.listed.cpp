// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>
#include <utility>

#include "keys.hpp"

namespace {
using namespace PHOTO::KEYS;

constexpr STRING::Hot HEAD = "keys";
constexpr Char STOP = '.';
constexpr Char RISE = 'a' - 'A';

auto written(Char sign) -> Flag {
  return (sign >= 'a' && sign <= 'z') || (sign >= '0' && sign <= '9');
}

auto lowered(Char sign) -> Char {
  return sign >= 'A' && sign <= 'Z' ? Char(sign + ::RISE) : sign;
}

auto place(const Row &row, const Vector<String> &order) {
  const auto at = [&order](const String &id) {
    return std::ranges::find(order, id) - order.begin();
  };
  return std::pair(at(id({.area = row.area})), at(id(row)));
}

}  // namespace

auto PHOTO::KEYS::id(const Row &row) -> String {
  String id = ::HEAD;
  for (const std::string_view text : {row.area, row.act}) {
    if (id.back() != ::STOP) id += ::STOP;
    for (const Char sign : text) {
      const Char low = ::lowered(sign);
      if (::written(low))
        id += low;
      else if (id.back() != ::STOP)
        id += ::STOP;
    }
  }
  while (id.back() == ::STOP) id.pop_back();
  return id;
}

auto PHOTO::KEYS::alike(const Row &one, const Row &other) -> Flag {
  return std::string_view(one.area) == other.area &&
         std::string_view(one.act) == other.act;
}

auto PHOTO::KEYS::listed(Vector<Row> rows, const Vector<String> &order)
  -> Vector<Row> {
  using Place = decltype(::place({}, order));
  Vector<std::pair<Place, Row>> placed;
  for (const Row &row : rows) placed.emplace_back(::place(row, order), row);
  std::ranges::stable_sort(placed, {}, &std::pair<Place, Row>::first);
  std::ranges::transform(placed, rows.begin(), &std::pair<Place, Row>::second);
  return rows;
}
