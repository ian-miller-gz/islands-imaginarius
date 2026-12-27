// SPDX-License-Identifier: AGPL-3.0-or-later
#include "split.asked.hpp"

#include <utility>

#include <island/gui/nga.hpp>
#include <island/input.hpp>

#include "split.internal.hpp"
#include "split.tabs.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;

void (*second)(Whole region, Whole number) = nullptr;

auto tabbed(Whole region, const String &id) -> Whole {
  const SPLIT::Stated &now = SPLIT::stated(region);
  for (Whole slot = 0; slot < now.places.size(); ++slot)
    if (id == SPLIT::tab(slot) || id == SPLIT::cross(slot))
      if (const Whole tab = now.places[slot].tab; tab < now.tabs.size())
        return now.tabs[tab].number;
  return NONE;
}

auto closes() -> Flag {
  static Flag down = false;
  const Flag now = INPUT::GET::pointer().middle;
  return !std::exchange(down, now) && now;
}

void told(void (*act)(Whole, Whole), Whole region, Whole number) {
  if (act != nullptr && number != NONE) act(region, number);
}

}  // namespace

void PHOTO::VIEWS::SPLIT::asked(void (*told)(Whole region, Whole number)) {
  ::second = told;
}

void PHOTO::VIEWS::SPLIT::ask() {
  static Flag middle = false;
  const Flag pressed = ::closes();
  middle = middle || pressed;
  for (const Whole region : {UPPER, LOWER}) {
    const GUI::Handle page = GET::page(region);
    if (!shown(region)) continue;
    if (pressed && FACE::GET::over() == page)
      ::told(taker().crossed, region, ::tabbed(region, GUI::GET::hover(page)));
    const GUI::NGA::Ask ask = GUI::NGA::GET::asked(page);
    if (!ask.asked) continue;
    if (!std::exchange(middle, false))
      ::told(::second, region, ::tabbed(region, ask.target));
  }
}
