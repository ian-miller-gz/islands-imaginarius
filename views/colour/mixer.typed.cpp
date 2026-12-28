// SPDX-License-Identifier: AGPL-3.0-or-later
#include "mixer.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace MIXER = COLOUR::MIXER;

String standing;
Flag forsaken = false;

auto escaped() -> Flag {
  ::forsaken = !::standing.empty();
  return false;
}

const Flag filed = STEPS::offer(
  STEPS::Step{.name = "before", .rank = STEPS::CELL, .escape = ::escaped});

void reached(GUI::Handle page) {
  const String now = String(GUI::GET::editing(page));
  if (now.empty() || GUI::GET::seated(page) || GUI::GET::held(page)) return;
  GUI::edit(page, now.c_str());
}

}  // namespace

auto PHOTO::VIEWS::COLOUR::MIXER::typed(GUI::Handle page, STRING::Hot id)
  -> Flag {
  if (GUI::GET::committed(page, id)) return true;
  return ::standing == id && !::forsaken && editing(page) != id;
}

auto PHOTO::VIEWS::COLOUR::MIXER::editing(GUI::Handle page) -> String {
  return GUI::GET::seated(page) ? String(GUI::GET::editing(page)) : String();
}

void PHOTO::VIEWS::COLOUR::MIXER::leave(GUI::Handle page) {
  const String now = String(GUI::GET::editing(page));
  for (const GUI::Event &event : GUI::GET::events(page))
    if (event.kind == GUI::Event::COMMITTED && event.id == now) {
      GUI::edit(page, "");
      ::standing.clear();
      return;
    }
}

void PHOTO::VIEWS::COLOUR::MIXER::note(GUI::Handle page) {
  ::reached(page);
  const String now = editing(page);
  if (!now.empty() && now != ::standing)
    GUI::set(
      page, now.c_str(),
      GUI::Caret{GUI::GET::text(page, now.c_str()).size(), 0});
  ::standing = now;
  ::forsaken = false;
}
