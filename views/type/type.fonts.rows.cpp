// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include "../../text.hpp"
#include "type.fonts.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::TYPING;

constexpr STRING::Hot NOTHING = "fonts.none";
constexpr Float SIZE = 14.0f, ROOM = 178.0f;

auto first(Whole row, Whole count) -> Whole {
  const Whole half = LIST::MOST / 2;
  const Whole last = count > LIST::MOST ? count - LIST::MOST : 0;
  return std::min(row > half ? row - half : 0, last);
}

auto sampled(GUI::Handle page, const String &id, const String &family) -> Flag {
  const STRING::Hot name = LIST::sample(family);
  const Flag made = *name != '\0';
  if (made) GUI::set(page, id.c_str(), GUI::Image{name});
  GUI::set(page, id.c_str(), GUI::Visibility{made});
  return made;
}

}  // namespace

void PHOTO::VIEWS::TYPING::LIST::seek(GUI::Handle page) {
  Standing &now = standing();
  const auto book = FONTS::book();
  now.whole = book->whole;
  now.found = TYPING::sought(FONTS::families(*book), now.sought);
  const Whole count = now.found.size();
  const auto at = std::ranges::find(now.found, now.tried);
  const Whole row = at == now.found.end() ? 0 : Whole(at - now.found.begin());
  GUI::set(page, ROWS, GUI::Rows{count});
  GUI::set(page, ROWS, GUI::Scroll{::first(row, count)});
  GUI::set(page, ROWS, GUI::Cursor{count == 0 ? GUI::Cursor::NONE : row});
  GUI::set(page, ::NOTHING, GUI::Visibility{count == 0});
  GUI::set(
    page, ::NOTHING,
    GUI::Text{PHOTO::TEXT::get(now.whole ? "fonts.none" : "fonts.seeking")});
  lay(page);
}

void PHOTO::VIEWS::TYPING::LIST::lay(GUI::Handle page) {
  const Standing &now = standing();
  const Whole from = GUI::GET::first(page, ROWS);
  const Whole cursor = GUI::GET::cursor(page, ROWS);
  Vector<String> bare;
  for (Whole row = 0; row < MOST && from + row < now.found.size(); ++row) {
    const String &family = now.found[from + row];
    const String id = std::format("{}.{}", ROWS, row);
    GUI::set(
      page, id.c_str(), GUI::Style{cursor == from + row ? "mark" : "entry"});
    GUI::set(
      page, (id + ".name").c_str(),
      GUI::Text{ROOM::cut(family, ::SIZE, ::ROOM)});
    if (!::sampled(page, id + ".sample", family)) bare.push_back(family);
  }
  draw(bare);
}
