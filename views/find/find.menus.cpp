// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>
#include <iterator>
#include <string_view>

#include "../../text.hpp"
#include "find.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace FIND = PHOTO::VIEWS::FIND;
using VIEWS::MENU::Row;

constexpr STRING::Hot APART = ", ", ALSO = ".also", OWN = "help.find";

auto rows() -> Vector<Row> {
  Vector<Row> rows = MENU::GET::filed();
  std::erase_if(rows, [](const Row &row) {
    return row.act == nullptr || *row.leads != '\0' ||
           std::string_view(row.id) == ::OWN || FIND::path(row.menu).empty();
  });
  std::ranges::stable_sort(rows, {}, [](const Row &row) {
    const STRING::Hot button = BAR::at(row.menu).id;
    return std::ranges::find(
             BAR::WORDS, std::string_view(button),
             [](const BAR::Word &word) {
               return std::string_view(word.button);
             }) -
           std::begin(BAR::WORDS);
  });
  return rows;
}

auto keyed(STRING::Hot act) -> String {
  if (*act == '\0') return {};
  const String keys = HEARING::spelled("", act);
  return keys.substr(0, keys.find(::APART));
}

auto twin(const Vector<Row> &rows, const Row &row) -> Flag {
  for (const Row &one : rows) {
    if (&one == &row) return false;
    if (one.act == row.act) return true;
  }
  return false;
}

void made(FIND::All &all, const MENU::Run &run) {
  const Vector<MENU::Item> items = run.items();
  const String place = FIND::path(run.menu);
  if (place.empty()) return;
  for (Whole item = 0; item < items.size(); ++item)
    FIND::add(
      all,
      {.text = items[item].text,
       .path = place,
       .key = items[item].key,
       .able = items[item].able},
      {.id = std::format("{} {}", run.menu, item),
       .act = [run, item] { run.take(item); },
       .kept = false});
}

}  // namespace

auto PHOTO::VIEWS::FIND::also(const String &id) -> String {
  const String row = id + ::ALSO;
  return PHOTO::TEXT::stated(row) ? PHOTO::TEXT::get(row) : String();
}

void PHOTO::VIEWS::FIND::menus(All &all) {
  const Vector<Row> rows = ::rows();
  for (const Row &row : rows) {
    if (::twin(rows, row)) continue;
    add(
      all,
      {.text = PHOTO::TEXT::get(row.id),
       .also = also(row.id),
       .path = path(row.menu),
       .key = ::keyed(row.key),
       .able = row.able == nullptr || row.able()},
      {.id = row.id, .act = [row] { MENU::act(row); }});
  }
}

void PHOTO::VIEWS::FIND::runs(All &all) {
  for (const MENU::Run &run : MENU::GET::runs()) ::made(all, run);
}
