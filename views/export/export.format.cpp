// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "../../export.hpp"
#include "export.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PHOTO::EXPORT::Format;
using VIEWS::EXPORT::standing;
namespace FORMATS = PHOTO::EXPORT;
namespace SENT = SESSION::EXPORT;

constexpr STRING::Hot BUTTON = "export.format";
constexpr STRING::Hot CHOSEN = "export.format.chosen";
constexpr STRING::Hot WINDOW = "export.window", FINE = "export.fine";
constexpr STRING::Hot SCALE = "export.scale", REST = "export.rest";
constexpr STRING::Hot SIDES[] = {"export.wide", "export.by", "export.high"};
constexpr Float ROW = 32;
auto offered() -> Vector<const Format *> {
  Vector<const Format *> all;
  for (const Format &one : FORMATS::formats())
    if (one.able == nullptr || one.able()) all.push_back(&one);
  return all;
}

void raised() {
  Vector<MENU::Item> items;
  for (const Format *one : ::offered())
    items.push_back(
      {.text = one->title, .ticked = one->name == standing().choice.format});
  MENU::raise(::BUTTON, items, {VIEWS::EXPORT::NAME, ::BUTTON});
}

void seated(GUI::Handle page, const Format &format) {
  Float north = GUI::GET::position(page, ::FINE).y;
  const auto laid = [&](STRING::Hot id, Flag shown) {
    GUI::set(page, id, GUI::Visibility{shown});
    GUI::set(page, id, GUI::Position{0.0f, north});
    north += shown ? ::ROW : 0.0f;
  };
  laid(::FINE, format.quality);
  laid(::SCALE, format.layered == nullptr);
  for (const STRING::Hot id : ::SIDES)
    GUI::set(page, id, GUI::Visibility{format.layered == nullptr});
  GUI::set(page, "export.sides", GUI::Visibility{format.layered != nullptr});
  GUI::set(page, ::REST, GUI::Position{0.0f, north});
  const auto deep = [page](STRING::Hot id) {
    return GUI::GET::extent(page, id);
  };
  GUI::set(
    page, ::WINDOW, GUI::Extent{deep(::WINDOW).w, north + deep(::REST).h});
}

}  // namespace

void PHOTO::VIEWS::EXPORT::choose(GUI::Handle page) {
  SENT::Choice &choice = standing().choice;
  if (GUI::GET::clicked(page, ::BUTTON)) ::raised();
  const Vector<const Format *> all = ::offered();
  if (const Whole row = MENU::taken(::BUTTON); row < all.size())
    choice.format = all[row]->name;
  const Format &format = *FORMATS::format(choice.format);
  GUI::set(page, ::CHOSEN, GUI::Text{format.title});
  ::seated(page, format);
  numbered(choice);
}
