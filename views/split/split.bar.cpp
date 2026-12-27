// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "split.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using GUI::Event;

constexpr STRING::Hot GROUND = "region.ground";
constexpr STRING::Hot REST = "divider", SHUT = "entry", KEYED = "accent";
constexpr STRING::Hot GREY = "surround", BLACK = "black";

struct Pull {
  Flag stands = false;
  Float written = 0.0f, share = SPLIT::SHARE;
};
Pull pulled;

auto pressed(GUI::Handle page) -> Flag {
  return std::ranges::any_of(GUI::GET::events(page), [](const Event &event) {
    return event.kind == Event::PRESSED && event.id == SPLIT::GRIP;
  });
}

void followed(Float at) {
  const ROOM::Box room = SPLIT::whole();
  if (at == ::pulled.written || room.h <= 0.0f) return;
  const Float deep = room.y + room.h - SPLIT::BAR - at;
  SPLIT::share(deep / room.h);
  if (SPLIT::GET::opened()) return;
  SPLIT::Standing shut = SPLIT::state();
  shut.share = ::pulled.share;
  SPLIT::stand(shut);
}

}  // namespace

void PHOTO::VIEWS::SPLIT::pull() {
  const GUI::Handle page = FACE::GET::page(BASE);
  if (::pressed(page)) {
    ::pulled.stands = true;
    ::pulled.share = state().share;
  }
  if (GUI::GET::clicked(page, GRIP)) open(!GET::opened());
  if (!::pulled.stands) return;
  ::followed(GUI::GET::position(page, GRIP).y);
  ::pulled.stands = GUI::GET::held(page);
}

void PHOTO::VIEWS::SPLIT::seat() {
  const GUI::Handle page = FACE::GET::page(BASE);
  const ROOM::Box window = ROOM::GET::window(), room = whole();
  const ROOM::Box bar = parts().bar;
  const Flag alone = ROOM::GET::kept().mode == ROOM::ALONE;
  const Float foot = bar.h <= 0.0f || GET::opened() ? room.y + room.h : bar.y;
  const STRING::Hot rest = GET::opened() ? ::REST : ::SHUT;
  ::pulled.written = bar.y;
  GUI::set(page, GRIP, GUI::Visibility{bar.h > 0.0f});
  GUI::set(page, GRIP, GUI::Position{bar.x, bar.y});
  GUI::set(page, GRIP, GUI::Extent{bar.w, bar.h});
  GUI::set(page, GRIP, GUI::Style{gripped() ? ::KEYED : rest});
  GUI::set(page, ::GROUND, GUI::Style{alone ? ::BLACK : ::GREY});
  GUI::set(page, ::GROUND, GUI::Position{room.x, room.y});
  GUI::set(
    page, ::GROUND, GUI::Extent{window.w - room.x - room.w, window.h - foot});
}
