// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "../../recipe.hpp"
#include "../../session.hpp"
#include "layers.fills.hpp"
#include "layers.lines.hpp"
#include "layers.order.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NUMBERS = "properties";

struct Followed {
  GUI::Handle page = GUI::NONE;
  Whole document = 0, layer = 0, first = 0, window = 0;
};
Followed last;

auto strayed(GUI::Handle page) -> Flag {
  const Vector<GUI::Event> &events = GUI::GET::events(page);
  const auto moved = [](const GUI::Event &event) {
    return event.kind == GUI::Event::SELECTED && event.id == LAYERS::LIST;
  };
  const auto clicked = [page](const GUI::Event &event) {
    return event.kind == GUI::Event::CLICKED &&
           LAYERS::part(page, String(event.id)).place != NONE;
  };
  return std::ranges::any_of(events, moved) &&
         (LAYERS::spent() || std::ranges::none_of(events, clicked));
}

void doubled(GUI::Handle page, const PICTURE::Picture &picture) {
  if (!GUI::GET::activated(page, LAYERS::LIST) || LAYERS::spent()) return;
  const Whole line = GUI::GET::cursor(page, LAYERS::LIST);
  const Whole place = line - GUI::GET::first(page, LAYERS::LIST);
  const LAYERS::Press press = LAYERS::pressed(page, LAYERS::GET::seat(place));
  if (press.control || press.shift || press.alt || press.layer == 0) return;
  if (press.cell == LAYERS::TITLE)
    return LAYERS::rename(press.document, press.layer);
  if (press.cell != LAYERS::THUMB) return;
  const PICTURE::Layer &layer = PICTURE::layer(picture, press.layer);
  if (layer.form == PICTURE::TYPE)
    return void(TYPING::open(press.document, press.layer));
  if (layer.rule && layer.rule->name == RECIPE::FILLS::SOLID)
    return LAYERS::FILLS::mix(press.document, press.layer);
  if (layer.rule) DOCK::show(::NUMBERS);
}

void shortened(GUI::Handle page, Whole document, Whole layer) {
  const Whole window = GUI::GET::window(page, LAYERS::LIST);
  if (window < std::exchange(::last.window, window))
    LAYERS::reveal(document, layer);
}

}  // namespace

void PHOTO::VIEWS::LAYERS::follow(
  GUI::Handle page, const PICTURE::Picture &picture) {
  ::doubled(page, picture);
  if (waits()) return;
  if (carried().layer != 0)
    return void(::last.first = GUI::GET::first(page, LIST));
  const Whole front = DOCUMENTS::GET::front();
  const Whole now = aimed(picture);
  if (line(now) == NONE && ::last.layer != now) unfold(front, now);
  const Whole row = line(now);
  const Flag strayed = ::strayed(page), anew = ::last.page != page;
  const Flag other = ::last.document != front || ::last.layer != now;
  if (other || anew || strayed || GUI::GET::cursor(page, LIST) != row)
    GUI::set(page, LIST, GUI::Cursor{row});
  if (strayed || (anew && !other))
    GUI::set(page, LIST, GUI::Scroll{::last.first});
  ::last = {page, front, now, GUI::GET::first(page, LIST), ::last.window};
  ::shortened(page, front, now);
}

void PHOTO::VIEWS::LAYERS::reveal(Whole document, Whole layer) {
  if (document != DOCUMENTS::GET::front()) return;
  unfold(document, layer);
  const GUI::Handle page = GET::page();
  const Whole row = line(layer);
  const Whole first = GUI::GET::first(page, LIST);
  const Whole window = GUI::GET::window(page, LIST);
  if (row == NONE || window == 0) return;
  const Whole least = row + 1 > window ? row + 1 - window : 0;
  GUI::set(page, LIST, GUI::Scroll{std::clamp(first, least, row)});
}
