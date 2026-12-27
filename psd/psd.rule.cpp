// SPDX-License-Identifier: AGPL-3.0-or-later
#include "psd.rule.hpp"

#include <algorithm>
#include <cmath>
#include <string_view>

namespace {
using namespace PHOTO;
using namespace PHOTO::PSD;

auto trades() -> Vector<Trade> & {
  static Vector<Trade> all;
  return all;
}

auto same(STRING::Hot one, std::string_view other) -> Flag {
  return std::string_view(one) == other;
}

}  // namespace

auto PHOTO::PSD::offer(const Trade &trade) -> Flag {
  Vector<Trade> &all = ::trades();
  std::erase_if(all, [&trade](const Trade &one) {
    return ::same(one.recipe, trade.recipe) && ::same(one.key, trade.key);
  });
  const auto key = [](const Trade &one) { return std::string_view(one.key); };
  all.insert(std::ranges::upper_bound(all, key(trade), {}, key), trade);
  return true;
}

auto PHOTO::PSD::trade(const PICTURE::Rule &rule) -> const Trade * {
  if (!rule) return nullptr;
  for (const Trade &one : ::trades())
    if (one.told != nullptr && ::same(one.recipe, rule->name)) return &one;
  return nullptr;
}

auto PHOTO::PSD::trade(const String &key) -> const Trade * {
  for (const Trade &one : ::trades())
    if (one.made != nullptr && ::same(one.key, key)) return &one;
  return nullptr;
}

auto PHOTO::PSD::numbers(STRING::Hot recipe) -> Numbers {
  const RECIPE::Row *row = RECIPE::row(recipe);
  return {row, row == nullptr ? SHEET::Values{} : SHEET::rest(row->sheet)};
}

void PHOTO::PSD::set(
  Numbers &numbers, STRING::Hot field, Float value, Whole page) {
  if (numbers.row == nullptr) return;
  const SHEET::Sheet &sheet = numbers.row->sheet;
  const Whole found = SHEET::find(sheet, field);
  if (found == NONE) return;
  const Whole at = SHEET::place(sheet, found, page, numbers.values);
  if (at < numbers.values.size()) numbers.values[at] = value;
}

auto PHOTO::PSD::told(
  const PICTURE::Recipe &recipe, STRING::Hot field, Whole page, Float by)
  -> std::int64_t {
  return std::llround(RECIPE::told(recipe, field, page) * by);
}

auto PHOTO::PSD::made(Numbers numbers) -> PICTURE::Rule {
  if (numbers.row == nullptr) return nullptr;
  return RECIPE::made(numbers.row->sheet.name, std::move(numbers.values));
}

auto PHOTO::PSD::greyed(const PICTURE::Rule &rule) -> PICTURE::Rule {
  const Trade *own = trade(rule);
  if (own == nullptr || own->greyed == nullptr) return rule;
  Numbers all{RECIPE::row(rule->name), rule->values};
  if (all.row == nullptr) return rule;
  own->greyed(all);
  return made(std::move(all));
}
