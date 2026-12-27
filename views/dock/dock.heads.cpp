// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <format>
#include <string_view>

#include <island/gui/tip.hpp>

#include "../../text.hpp"
#include "dock.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCK = PHOTO::VIEWS::DOCK;
using DOCK::Panel;
using PHOTO::DOCK::HEAD;

constexpr STRING::Hot CHOSEN = "selected", REST = "entry";
constexpr STRING::Hot FOLD = "dock.fold.tooltip", SHOW = "dock.show.tooltip";
constexpr Float SIZE = 13.0f, PAD = 16.0f, WEST = 4.0f;
constexpr Float RIM = 1.0f;

auto tab(Whole group, Whole slot) -> String {
  return std::format("heads.{}.tab.{}", group, slot);
}

auto wide(const String &text) -> Float {
  return std::ceil(ROOM::wide(text, ::SIZE));
}

auto spared(const Vector<Panel> &some, Float room) -> Float {
  Float whole = 2 * ::WEST;
  for (const Panel &one : some)
    whole += ::wide(PHOTO::TEXT::get(one.title)) + ::PAD;
  return some.empty() ? 0.0f
                      : std::ceil(std::max(whole - room, 0.0f) / some.size());
}

void dressed(
  GUI::Handle page, const String &id, const Panel &one, const String &shown) {
  const Flag stands = DOCK::GET::shown(one.name);
  const String &text = PHOTO::TEXT::get(one.title);
  const String hint = VIEWS::TEXT::told(
    stands ? ::FOLD : ::SHOW,
    *one.key == '\0' ? String() : HEARING::spelled("Panels", one.key));
  const Flag front = DOCK::front(one.group)->name == String(one.name);
  GUI::set(page, id.c_str(), GUI::Style{front ? ::CHOSEN : ::REST});
  GUI::set(page, id.c_str(), GUI::Text{shown});
  GUI::TIP::note(
    page, id.c_str(), shown == text ? hint : text + ". " + hint);
}

void tabs(GUI::Handle page, Whole group) {
  const Vector<Panel> some = DOCK::panels(group);
  const Float spare = ::spared(some, DOCK::box(group).w);
  Float x = ::WEST;
  for (Whole slot = 0; slot < DOCK::TABS; ++slot) {
    const String id = ::tab(group, slot);
    GUI::set(page, id.c_str(), GUI::Visibility{slot < some.size()});
    if (slot >= some.size()) continue;
    const String &text = PHOTO::TEXT::get(some[slot].title);
    const Float full = ::wide(text), broad = full + ::PAD - spare;
    GUI::set(page, id.c_str(), GUI::Position{x, ::RIM});
    GUI::set(page, id.c_str(), GUI::Extent{broad, HEAD - 2 * ::RIM});
    ::dressed(page, id, some[slot], ROOM::cut(text, ::SIZE, broad - 2.0f));
    x += broad;
  }
}

}  // namespace

void PHOTO::VIEWS::DOCK::heads(GUI::Handle page) {
  for (Whole group = 0; group < GROUPS; ++group)
    if (box(group).h > 0.0f) ::tabs(page, group);
}

void PHOTO::VIEWS::DOCK::press() {
  const GUI::Handle page = FACE::GET::page(HEADS);
  for (Whole group = 0; group < GROUPS; ++group) {
    const Vector<Panel> some = panels(group);
    for (Whole slot = 0; slot < some.size(); ++slot)
      if (GUI::GET::clicked(page, ::tab(group, slot).c_str()))
        static_cast<void>(toggle(some[slot].name));
  }
}
