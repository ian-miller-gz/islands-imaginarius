// SPDX-License-Identifier: AGPL-3.0-or-later
#include "palette.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot ADD = "swatches.add", DELETE = "swatches.delete";
constexpr STRING::Hot ABLE = "entry", IDLE = "idle", MARK = ".mark";

void able(GUI::Handle page, STRING::Hot id, Flag able) {
  const STRING::Hot style = able ? ::ABLE : ::IDLE;
  const String mark = String(id) + ::MARK;
  GUI::set(page, id, GUI::Style{style});
  GUI::set(page, mark.c_str(), GUI::GET::style(page, style).edge);
}

}  // namespace

void PHOTO::VIEWS::PALETTE::dress() {
  const GUI::Handle page = GET::page();
  const Whole front = DOCUMENTS::GET::front();
  ::able(page, ::ADD, front != 0);
  ::able(page, ::DELETE, GET::aimed(front) != NONE);
  ::able(page, MORE, front != 0);
}

void PHOTO::VIEWS::PALETTE::buttons() {
  const GUI::Handle page = GET::page();
  const Whole front = DOCUMENTS::GET::front();
  if (front == 0) return;
  if (GUI::GET::clicked(page, ::ADD)) add(front);
  if (GUI::GET::clicked(page, ::DELETE)) remove(front);
  if (GUI::GET::clicked(page, MORE)) MENU::raise(PAGE, {PAGE, MORE});
}
