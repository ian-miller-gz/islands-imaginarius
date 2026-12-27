// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include "../../text.hpp"
#include "raised.menu.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using MENU::Line;
using MENU::Row;
using MENU::Run;

constexpr Whole GROUP = 100;
constexpr STRING::Hot APART = ", ";

auto leads(const Row &row) -> Flag { return *row.leads != '\0'; }

auto lively(std::string_view menu) -> Flag {
  return std::ranges::any_of(
           MENU::GET::filed(),
           [&](const Row &row) {
             return menu == row.menu && !::leads(row) &&
                    (row.able == nullptr || row.able());
           }) ||
         std::ranges::any_of(MENU::GET::runs(), [&](const Run &run) {
           return menu == run.menu && !run.items().empty();
         });
}

auto able(const Row &row) -> Flag {
  if (row.able != nullptr && !row.able()) return false;
  return !::leads(row) || ::lively(row.leads);
}

auto keyed(const Row &row) -> String {
  if (*row.key == '\0') return {};
  const String keys = HEARING::spelled("", row.key);
  return keys.substr(0, keys.find(::APART));
}

auto drawn(const Row &row) -> Line {
  return {
    .text = PHOTO::TEXT::get(row.id),
    .key = ::keyed(row),
    .able = ::able(row),
    .ticked = row.ticked != nullptr && row.ticked(),
    .id = row.id,
    .act = ::leads(row) ? nullptr : row.act,
    .leads = row.leads,
    .rank = row.rank};
}

void made(const Run &run, Vector<Line> &lines) {
  const Vector<MENU::Item> items = run.items();
  for (Whole item = 0; item < items.size(); ++item)
    lines.push_back(
      {.text = items[item].text,
       .key = items[item].key,
       .able = items[item].able,
       .ticked = items[item].ticked,
       .begins = items[item].begins,
       .take = run.take,
       .item = item,
       .rank = run.rank});
}

}  // namespace

auto PHOTO::VIEWS::MENU::lines(STRING::Hot menu) -> Vector<Line> {
  const std::string_view sought = menu;
  Vector<Line> lines;
  for (const Row &row : MENU::GET::filed())
    if (sought == row.menu && (!::leads(row) || GET::stocked(row.leads)))
      lines.push_back(::drawn(row));
  for (const Run &run : MENU::GET::runs())
    if (sought == run.menu) ::made(run, lines);
  std::ranges::stable_sort(lines, {}, &Line::rank);
  for (Whole row = 1; row < lines.size(); ++row)
    if (lines[row].rank / ::GROUP != lines[row - 1].rank / ::GROUP)
      lines[row].begins = true;
  if (!lines.empty()) lines.front().begins = false;
  return lines;
}
