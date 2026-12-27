// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include <island/gui/nga.hpp>

#include "../../disk.hpp"
#include "../../tools.hpp"
#include "strip.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace SLOTS = PHOTO::TOOLS::SLOTS;

constexpr Float HOLD = 0.3f;
constexpr Float PAIR = 0.4f;

struct Held {
  Whole slot = NONE;
  Float since = 0.0f;
  Flag risen = false;
};
Held held;

struct Clicked {
  Whole slot = NONE;
  Float since = 0.0f;
};
Clicked clicked;

auto twice(Whole slot) -> Flag {
  const Float now = DISK::GET::clock();
  const Clicked last = std::exchange(::clicked, {slot, now});
  return last.slot == slot && now - last.since < ::PAIR;
}

void take(Whole slot) {
  const auto seats = ROSTER::GET::seats();
  const Whole tool = SLOTS::shown(seats, ROSTER::GET::place(), slot);
  if (STRIP::GROUP::stands()) MENU::lower();
  if (tool == NONE) return;
  const ROSTER::Tool &one = ROSTER::GET::tools()[tool];
  ROSTER::take(one.name);
  if (::twice(slot) && one.twice != nullptr) one.twice();
}

void release(GUI::Handle page) {
  const Held last = std::exchange(::held, {});
  if (!last.risen || !STRIP::GROUP::stands()) return;
  const Whole item = STRIP::GROUP::row(GUI::GET::spot(page));
  if (item == NONE) return;
  MENU::lower();
  STRIP::GROUP::choose(item);
}

void hold(GUI::Handle page) {
  if (::held.slot == NONE) return;
  if (!GUI::GET::held(page)) return ::release(page);
  if (::held.risen && STRIP::GROUP::stands())
    MENU::point(STRIP::GROUP::row(GUI::GET::spot(page)));
  if (::held.risen) return;
  if (DISK::GET::clock() - ::held.since < ::HOLD) return;
  ::held.risen = true;
  STRIP::GROUP::raise(::held.slot);
}

void ask(GUI::Handle page) {
  const GUI::NGA::Ask ask = GUI::NGA::GET::asked(page);
  if (!ask.asked) return;
  if (const Whole slot = STRIP::slot(ask.target); slot != NONE)
    STRIP::GROUP::raise(slot);
}

}  // namespace

void PHOTO::VIEWS::STRIP::press(GUI::Handle page) {
  STRIP::GROUP::choose(MENU::taken(STRIP::PAGE));
  for (const GUI::Event &event : GUI::GET::events(page)) {
    const Whole slot = STRIP::slot(event.id);
    if (slot == NONE) continue;
    if (event.kind == GUI::Event::PRESSED) ::held = {slot, DISK::GET::clock()};
    if (event.kind == GUI::Event::CLICKED && !::held.risen) ::take(slot);
  }
  ::hold(page);
  ::ask(page);
}
