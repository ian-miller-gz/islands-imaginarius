// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../text.hpp"
#include "sized.new.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
using SESSION::BLANK::Blank;

constexpr STRING::Hot NAME = "new.name", UNTITLED = "picture.untitled";
constexpr STRING::Hot GROUND = "layer.background", LARGE = "note.over";

struct Held {
  Flag stands = false;
  Blank blank;
  String name;
};
Held held;

auto seed() -> String {
  return SESSION::FILING::GET::free(PHOTO::TEXT::get(::UNTITLED));
}

auto offered() -> Blank {
  Blank blank = SESSION::BLANK::GET::blank();
  if (!SESSION::CLIPBOARD::GET::held()) return blank;
  blank.size = SESSION::CLIPBOARD::GET::clip().size;
  blank.dots = Blank{}.dots;
  return blank;
}

auto named() -> String {
  const String name = PHOTO::PALETTE::NAMES::typed(::held.name);
  return name == ::seed() ? String() : name;
}

}  // namespace

auto PHOTO::VIEWS::SIZED::MADE::wanted() -> Blank & { return ::held.blank; }

void PHOTO::VIEWS::SIZED::MADE::begin(GUI::Handle page) {
  if (!::held.stands) ::held = {true, ::offered(), ::seed()};
  GUI::set(page, ::NAME, GUI::Text{::held.name});
  GUI::edit(page, ::NAME);
  GUI::set(page, ::NAME, GUI::Caret{::held.name.size(), 0});
}

auto PHOTO::VIEWS::SIZED::MADE::name(GUI::Handle page) -> Flag {
  const Flag open = GUI::GET::seated(page) && GUI::GET::editing(page) == ::NAME;
  const Flag ended = GUI::GET::committed(page, ::NAME);
  if (open || ended)
    ::held.name = String(GUI::GET::text(page, ::NAME));
  else
    GUI::set(page, ::NAME, GUI::Text{::held.name});
  return ended;
}

auto PHOTO::VIEWS::SIZED::MADE::end(RAISED::Leaving) -> Flag {
  ::held.stands = false;
  return true;
}

void PHOTO::VIEWS::SIZED::MADE::create() {
  const Blank blank = wanted();
  if (!PICTURE::fits(blank.size)) return FOOT::note(FOOT::TOLD, ::LARGE);
  PICTURE::Picture picture =
    SESSION::BLANK::made(blank, SESSION::COLOURS::GET::second());
  PICTURE::Layer &layer = picture.layers.front();
  if (layer.tiles.table) layer.facts.name = PHOTO::TEXT::get(::GROUND);
  SESSION::BLANK::keep(blank);
  const String name = ::named();
  RAISED::lower();
  static_cast<void>(DOCUMENTS::open(std::move(picture), {.name = name}));
}
