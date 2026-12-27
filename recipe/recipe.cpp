// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>
#include <utility>

#include "recipe.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::RECIPE;

auto filed() -> Vector<Row> & {
  static Vector<Row> rows;
  return rows;
}

auto named(const Row &row) -> std::string_view { return row.sheet.name; }

}  // namespace

auto PHOTO::RECIPE::offer(const Row &row) -> Flag {
  Vector<Row> &rows = ::filed();
  const auto at = std::ranges::lower_bound(rows, ::named(row), {}, ::named);
  if (at != rows.end() && ::named(*at) == ::named(row)) return false;
  rows.insert(at, row);
  return true;
}

auto PHOTO::RECIPE::rows() -> const Vector<Row> & { return ::filed(); }

auto PHOTO::RECIPE::row(const String &name) -> const Row * {
  const Vector<Row> &rows = ::filed();
  const auto at =
    std::ranges::lower_bound(rows, std::string_view(name), {}, ::named);
  return at != rows.end() && ::named(*at) == name ? &*at : nullptr;
}

auto PHOTO::RECIPE::made(
  const String &name, SHEET::Values values, Vector<String> words)
  -> PICTURE::Rule {
  const Row *row = RECIPE::row(name);
  if (row) values = SHEET::held(row->sheet, std::move(values));
  auto made = std::make_shared<PICTURE::Recipe>(
    name, std::move(values), std::move(words), nullptr);
  if (row && row->point) made->point = row->point(*made);
  return made;
}

auto PHOTO::RECIPE::told(
  const PICTURE::Recipe &recipe, STRING::Hot field, Whole page) -> Float {
  const Row *row = RECIPE::row(recipe.name);
  return row ? SHEET::told(row->sheet, recipe.values, field, page) : 0;
}
