// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <format>

#include "dock.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCK = PHOTO::VIEWS::DOCK;
using DOCK::Panel;

constexpr Float WIDE = 3.0f, LEAST = 24.0f;

struct Gone {
  String name;
  Float by = 0.0f;
};
std::array<Gone, DOCK::GROUPS> gone;

auto wished(const Panel &panel) -> Float {
  const Flag moves = panel.wanted != nullptr && *panel.body != '\0';
  return moves ? std::ceil(panel.wanted()) : 0.0f;
}

auto kept(const Panel &panel, GUI::Handle page) -> Flag {
  const auto &events = GUI::GET::events(page);
  if (std::ranges::contains(events, GUI::Event::DIALLED, &GUI::Event::kind))
    return true;
  const String over = String(GUI::GET::hover(page));
  return std::ranges::any_of(
    FACE::GET::lists(panel.page), [&](const String &list) {
      return over == list || over.starts_with(list + ".");
    });
}

auto turned(const Panel &panel, GUI::Handle page) -> Float {
  const INPUT::Pointer pointer = INPUT::GET::pointer();
  if (pointer.wheel == 0.0f || pointer.control) return 0.0f;
  if (FACE::GET::over() != page || ::kept(panel, page)) return 0.0f;
  return pointer.wheel;
}

void moved(const Panel &panel, Gone &gone) {
  const GUI::Handle page = FACE::GET::page(panel.page);
  const ROOM::Box room = DOCK::GET::room(panel.name);
  const Float wished = ::wished(panel);
  if (gone.name != panel.name) gone = {panel.name};
  if (wished <= 0.0f || room.h <= 0.0f || page == GUI::NONE) return;
  gone.by = PHOTO::DOCK::scrolled(
    gone.by, ::turned(panel, page), wished, room.h);
  GUI::set(page, panel.body, GUI::Position{0.0f, -gone.by});
  GUI::set(
    page, panel.body, GUI::Extent{room.w, std::max(wished, room.h)});
}

}  // namespace

void PHOTO::VIEWS::DOCK::scroll() {
  for (Whole group = 0; group < GROUPS; ++group)
    if (const Panel *one = front(group); one != nullptr)
      ::moved(*one, ::gone[group]);
}

void PHOTO::VIEWS::DOCK::thumbs(GUI::Handle page) {
  for (Whole group = 0; group < GROUPS; ++group) {
    const Panel *one = front(group);
    const ROOM::Box room = one == nullptr ? ROOM::Box{} : GET::room(one->name);
    const Float wished = one == nullptr ? 0.0f : ::wished(*one);
    const String id = std::format("heads.{}.thumb", group);
    const Flag stands = room.h > 0.0f && wished > room.h;
    GUI::set(page, id.c_str(), GUI::Visibility{stands});
    if (!stands) continue;
    const Float deep = std::max(room.h * room.h / wished, ::LEAST);
    const Float way = (room.h - deep) / (wished - room.h);
    const Float y = PHOTO::DOCK::HEAD + ::gone[group].by * way;
    GUI::set(page, id.c_str(), GUI::Position{room.w - ::WIDE - 1.0f, y});
    GUI::set(page, id.c_str(), GUI::Extent{::WIDE, deep});
  }
}
