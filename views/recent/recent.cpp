// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../session.hpp"
#include "../../views.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace KEPT = SESSION::RECENT;

constexpr STRING::Hot PLACE = "file.recent";
constexpr Whole FIRST = 10, LAST = 110;
constexpr Float WIDEST = 360.0f, SIZE = 14.0f;

auto made() -> Vector<MENU::Item> {
  Vector<MENU::Item> items;
  for (const String &one : KEPT::shown(KEPT::GET::paths()))
    items.push_back({.text = ROOM::cut(one, ::SIZE, ::WIDEST)});
  return items;
}

void taken(Whole item) {
  const Vector<String> paths = KEPT::GET::paths();
  if (item < paths.size()) SESSION::FILING::open(paths[item]);
}

const Flag filed =
  MENU::offer(
    MENU::Run{
      .menu = ::PLACE, .rank = ::FIRST, .items = ::made, .take = ::taken}) &&
  MENU::offer(
    MENU::Row{
      .menu = ::PLACE,
      .id = "file.clear",
      .rank = ::LAST,
      .act = KEPT::clear,
      .able = [] { return !KEPT::GET::paths().empty(); }});

}  // namespace
