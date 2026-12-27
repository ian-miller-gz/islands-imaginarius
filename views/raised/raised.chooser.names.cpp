// SPDX-License-Identifier: AGPL-3.0-or-later
#include "raised.chooser.names.hpp"

#include "../../text.hpp"
#include "../views.room.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr STRING::Hot WHERE = "where", CELL = "field", ROWS = "listing";
constexpr STRING::Hot TITLES[] = {"chooser.open", "chooser.save"};
constexpr STRING::Hot DOTS = "…";
constexpr std::string_view BARE = "  (nothing to list)";
constexpr Char BETWEEN = '/';
constexpr Float LETTERS = 16.0f, WIDE = 428.0f;

CHOOSER::Ask asked;
String folder, name;
Flag fresh = false;

auto stroked(const String &path) -> String {
  return path.empty() || path.back() == ::BETWEEN ? path : path + ::BETWEEN;
}

auto shortened(String path, Float room) -> String {
  if (path.size() > 1 && path.back() == ::BETWEEN) path.pop_back();
  const Whole most = Whole(room / ROOM::wide(" ", ::LETTERS));
  if (path.size() <= most) return path;
  Whole west = most / 3, east = path.size() - (most - west - 1);
  while (west > 0 && (path[west] & 0xc0) == 0x80) --west;
  while (east < path.size() && (path[east] & 0xc0) == 0x80) ++east;
  return path.substr(0, west) + ::DOTS + path.substr(east);
}

void placed(GUI::Handle page) {
  String said = String(GUI::GET::text(page, ::WHERE));
  const Flag bare = said.ends_with(::BARE);
  if (bare) said.erase(said.size() - ::BARE.size());
  ::folder = ::stroked(said);
  const auto filled = [](const String &path) {
    return PHOTO::TEXT::fill("chooser.bare", {path, ::asked.ending});
  };
  const Flag told = bare && !::asked.ending.empty();
  const Float taken = told ? ROOM::wide(filled(""), ::LETTERS) : 0.0f;
  const String path = ::shortened(said, ::WIDE - taken);
  const String line = told ? filled(path) : path;
  GUI::set(page, ::WHERE, GUI::Text{line});
}

void worded(GUI::Handle page) {
  GUI::set(page, "title", GUI::Text{PHOTO::TEXT::get(::TITLES[::asked.mode])});
  GUI::set(page, "prompt", GUI::Text{PHOTO::TEXT::get("chooser.name")});
}

void written(GUI::Handle page) {
  String text = String(GUI::GET::text(page, ::CELL));
  if (!text.starts_with(::folder)) return void(::name = text);
  text.erase(0, ::folder.size());
  const Flag walks = text.empty() || text.back() == ::BETWEEN || text == "..";
  if (walks && ::asked.mode == CHOOSER::SAVE) text = ::name;
  ::name = text;
  GUI::set(page, ::CELL, GUI::Text{text});
  const Whole stem = std::min(text.rfind('.'), text.size());
  GUI::set(page, ::CELL, GUI::Caret{stem, ::fresh ? 0 : stem});
}

}  // namespace

auto PHOTO::VIEWS::CHOOSER::begun(const Ask &ask) -> String {
  ::asked = ask;
  ::fresh = true;
  ::name = ask.name;
  if (!ask.name.empty() && !ask.name.ends_with(ask.ending))
    ::name += ask.ending;
  return ::stroked(ask.folder) + ::name;
}

auto PHOTO::VIEWS::CHOOSER::named(GUI::Handle page) -> Flag {
  ::worded(page);
  ::placed(page);
  ::written(page);
  ::fresh = false;
  return ::asked.mode == OPEN && GUI::GET::activated(page, ::ROWS) &&
         !::name.empty() && ::name.back() != ::BETWEEN;
}

auto PHOTO::VIEWS::CHOOSER::whole(const String &text) -> String {
  const Flag own =
    text.empty() || text.front() == ::BETWEEN || text.front() == '~';
  return own ? text : ::folder + text;
}
