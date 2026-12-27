// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>

#include "../../session.hpp"
#include "find.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr Whole KEPT = 8, HEAD = 100;
constexpr Char GAP = ' ';
constexpr std::string_view FILTER = "filter";
constexpr std::string_view PASSED[] = {"edit.undo", "edit.redo", "help.find"};

auto held() -> Vector<String> & {
  static Vector<String> ids;
  return ids;
}

auto written(Whole) -> String {
  String line;
  for (const String &id : ::held()) line += (line.empty() ? "" : " ") + id;
  return line;
}

auto set(Whole, const String &line) -> Flag {
  ::held() = STRING::split(line, ::GAP);
  std::erase(::held(), String());
  if (::held().size() > ::KEPT) ::held().resize(::KEPT);
  return true;
}

auto last() -> String {
  for (const MENU::Row &row : MENU::GET::filed())
    if (
      row.menu == ::FILTER && row.rank < ::HEAD && row.act != nullptr &&
      (row.able == nullptr || row.able()))
      return row.id;
  return {};
}

const Flag filed = SESSION::VALUES::offer(
  {.key = "find.recent", .get = ::written, .set = ::set});

}  // namespace

void PHOTO::VIEWS::FIND::remember(const String &id) {
  if (std::ranges::contains(::PASSED, id)) return;
  Vector<String> &ids = ::held();
  std::erase(ids, id);
  ids.insert(ids.begin(), id);
  if (ids.size() > ::KEPT) ids.resize(::KEPT);
}

auto PHOTO::VIEWS::FIND::recent(const All &all) -> Vector<Whole> {
  Vector<String> ids = ::held();
  ids.insert(ids.begin(), ::last());
  Vector<Whole> places;
  for (const String &id : ids) {
    const auto at = std::ranges::find(all.deeds, id, &Deed::id);
    const Whole place = Whole(at - all.deeds.begin());
    if (at != all.deeds.end() && !std::ranges::contains(places, place))
      places.push_back(place);
  }
  return places;
}

auto PHOTO::VIEWS::FIND::GET::recent() -> const Vector<String> & {
  return ::held();
}
