// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../text.hpp"
#include "sized.hpp"
#include "sized.new.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SESSION::BLANK::Preset;
using SIZED::MADE::wanted;

constexpr STRING::Hot BUTTON = "new.preset", CHOSEN = "new.preset.chosen";
constexpr STRING::Hot SIDES = "new.preset.sides", CUSTOM = "new.custom";
constexpr STRING::Hot CLIPBOARD = "new.clipboard", LIT = "selected";
constexpr STRING::Hot GROUNDS[] = {"new.white", "new.clear", "new.back"};

auto offered() -> Vector<Preset> {
  Vector<Preset> all = SESSION::BLANK::presets();
  if (SESSION::CLIPBOARD::GET::held())
    all.insert(
      all.begin(), {::CLIPBOARD, SESSION::CLIPBOARD::GET::clip().size});
  return all;
}

auto stands(const Preset &one) -> Flag {
  const auto &[w, h] = wanted().size;
  const Flag turned = one.size == PICTURE::Size{h, w};
  return (one.size == wanted().size || turned) && one.dots == wanted().dots;
}

void raised() {
  Vector<MENU::Item> items;
  for (const Preset &one : ::offered())
    items.push_back(
      {.text = PHOTO::TEXT::get(one.id),
       .key = PHOTO::TEXT::fill(
         ::SIDES, {std::to_string(one.size.w), std::to_string(one.size.h)}),
       .ticked = ::stands(one)});
  MENU::raise(::BUTTON, items, {SIZED::NEW, ::BUTTON});
}

}  // namespace

void PHOTO::VIEWS::SIZED::MADE::presets(GUI::Handle page) {
  if (GUI::GET::clicked(page, ::BUTTON)) ::raised();
  const Vector<Preset> all = ::offered();
  if (const Whole row = MENU::taken(::BUTTON); row < all.size()) {
    wanted().size = all[row].size;
    wanted().dots = all[row].dots;
  }
  const auto at = std::ranges::find_if(all, ::stands);
  const STRING::Hot name = at == all.end() ? ::CUSTOM : at->id;
  GUI::set(page, ::CHOSEN, GUI::Text{PHOTO::TEXT::get(name)});
}

void PHOTO::VIEWS::SIZED::MADE::grounds(GUI::Handle page) {
  for (Whole ground = 0; ground < std::size(::GROUNDS); ++ground)
    if (GUI::GET::clicked(page, ::GROUNDS[ground]))
      wanted().ground = SESSION::BLANK::Ground(ground);
  for (Whole ground = 0; ground < std::size(::GROUNDS); ++ground) {
    const Flag chosen = wanted().ground == SESSION::BLANK::Ground(ground);
    GUI::set(page, ::GROUNDS[ground], GUI::Style{chosen ? ::LIT : "word"});
  }
}
