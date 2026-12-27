// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>
#include <tuple>

#include "raised.menu.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using MENU::Row;
using MENU::Run;

auto filed() -> Vector<Row> & {
  static Vector<Row> rows;
  return rows;
}

auto runs() -> Vector<Run> & {
  static Vector<Run> runs;
  return runs;
}

}  // namespace

auto PHOTO::VIEWS::MENU::offer(const Row &row) -> Flag {
  const auto place = [](const Row &one) {
    return std::tuple(
      std::string_view(one.menu), one.rank, std::string_view(one.id));
  };
  Vector<Row> &rows = ::filed();
  rows.insert(std::ranges::upper_bound(rows, place(row), {}, place), row);
  return true;
}

auto PHOTO::VIEWS::MENU::offer(const Run &run) -> Flag {
  ::runs().push_back(run);
  return true;
}

auto PHOTO::VIEWS::MENU::GET::filed() -> const Vector<Row> & {
  return ::filed();
}

auto PHOTO::VIEWS::MENU::GET::runs() -> const Vector<Run> & { return ::runs(); }

auto PHOTO::VIEWS::MENU::GET::stocked(std::string_view menu) -> Flag {
  return std::ranges::any_of(
           ::runs(), [&](const Run &run) { return menu == run.menu; }) ||
         std::ranges::any_of(::filed(), [&](const Row &row) {
           return menu == row.menu &&
                  (*row.leads == '\0' || stocked(row.leads));
         });
}
