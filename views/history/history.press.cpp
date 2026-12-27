// SPDX-License-Identifier: AGPL-3.0-or-later
#include "history.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

constexpr Char DOT = '.';

auto place(const String &id) -> Whole {
  const String head = String(PAST::LIST) + ::DOT;
  if (!id.starts_with(head)) return NONE;
  const String rest = id.substr(head.size());
  return STRING::number<Whole>(rest.substr(0, rest.find(::DOT)), NONE);
}

}  // namespace

void PHOTO::VIEWS::PAST::press(GUI::Handle page, Whole document) {
  if (!SESSION::DOCUMENTS::GET::stands(document)) return;
  for (const GUI::Event &event : GUI::GET::events(page)) {
    if (event.kind != GUI::Event::CLICKED) continue;
    const Whole place = ::place(String(event.id));
    if (place == NONE) continue;
    return void(STEPS::walk(GUI::GET::first(page, LIST) + place));
  }
}
