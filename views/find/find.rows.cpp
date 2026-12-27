// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <format>

#include "find.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace FIND = PHOTO::VIEWS::FIND;

constexpr STRING::Hot WINDOW = "find.window", NOTHING = "find.none";
constexpr Float SIZE = 14.0f, SMALL = 13.0f, DOWN = 5.0f, DEEP = 16.0f;
constexpr Float EDGE = 14.0f, APART = 12.0f, LEAST = 120.0f;
constexpr Float TOP = 68.0f, PITCH = 26.0f, SLACK = 1.0f, FOOT = 5.0f;

auto dressed(Flag able, Flag lit) -> STRING::Hot {
  if (lit) return "mark";
  return able ? "entry" : "idle";
}

void written(
  GUI::Handle page, const String &row, const FIND::Entry &one, Float wide) {
  const String name = row + ".name", path = row + ".path", key = row + ".key";
  const Float keyed = std::ceil(ROOM::wide(one.key, ::SMALL));
  const Float room =
    wide - 2 * ::EDGE - (keyed > 0.0f ? keyed + ::APART : 0.0f);
  const String text = ROOM::cut(one.text, ::SIZE, room - ::LEAST);
  const Float from = std::ceil(ROOM::wide(text, ::SIZE)) + ::APART;
  GUI::set(page, name.c_str(), GUI::Text{text});
  GUI::set(
    page, name.c_str(),
    one.able ? GUI::GET::style(page, "ink").color
             : GUI::GET::style(page, "idle").edge);
  GUI::set(page, path.c_str(), GUI::Position{::EDGE + from, ::DOWN});
  GUI::set(
    page, path.c_str(), GUI::Text{ROOM::cut(one.path, ::SMALL, room - from)});
  GUI::set(page, key.c_str(), GUI::Extent{keyed, ::DEEP});
  GUI::set(page, key.c_str(), GUI::Text{one.key});
  for (const String &part : {path, key})
    GUI::set(
      page, part.c_str(),
      one.able ? GUI::GET::style(page, "muted").color
               : GUI::GET::style(page, "idle").edge);
}

void sized(GUI::Handle page, Whole count, Float wide) {
  const Float deep = ::PITCH * Float(std::clamp<Whole>(count, 1, FIND::MOST));
  GUI::set(page, ::WINDOW, GUI::Extent{wide, ::TOP + deep + ::FOOT});
  GUI::set(page, FIND::ROWS, GUI::Extent{wide, deep + ::SLACK});
  GUI::set(page, FIND::ROWS, GUI::Rows{count});
  GUI::set(page, ::NOTHING, GUI::Visibility{count == 0});
}

}  // namespace

void PHOTO::VIEWS::FIND::lay(GUI::Handle page) {
  const Standing &now = standing();
  const Float wide = GUI::GET::extent(page, ::WINDOW).w;
  ::sized(page, now.found.size(), wide);
  const Whole first = GUI::GET::first(page, ROWS);
  const Whole cursor = GUI::GET::cursor(page, ROWS);
  for (Whole row = 0; row < MOST && first + row < now.found.size(); ++row) {
    const Entry &one = now.all.entries[now.found[first + row]];
    const String id = std::format("{}.{}", ROWS, row);
    GUI::set(
      page, id.c_str(), GUI::Style{::dressed(one.able, cursor == first + row)});
    ::written(page, id, one, wide);
  }
}
