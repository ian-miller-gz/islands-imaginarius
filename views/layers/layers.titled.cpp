// SPDX-License-Identifier: AGPL-3.0-or-later
#include <common/unicode.hpp>
#include <island/gui/tip.hpp>

#include "layers.marks.hpp"
#include "layers.order.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Layer;

constexpr Float SIZE = 14.0f, INK = 4.0f, NAME = 15.0f;
constexpr Whole TAIL = 7;
constexpr STRING::Hot DOTS = "…";

auto folded(const String &name, Float room) -> String {
  Whole at = name.size();
  for (Whole sign = 0; sign < TAIL && at > 0; ++sign) UNICODE::rewind(name, at);
  const String tail = DOTS + name.substr(at);
  Whole last = at;
  while (last > 0 && ROOM::wide(name.substr(0, last) + tail, ::SIZE) > room)
    UNICODE::rewind(name, last);
  return last == 0 ? ROOM::cut(name, ::SIZE, room)
                   : name.substr(0, last) + tail;
}

auto fitted(const String &name, Float room) -> String {
  return ROOM::wide(name, ::SIZE) <= room ? name : ::folded(name, room);
}

auto wide(GUI::Handle page, const Layer &layer, Float west) -> Float {
  const PICTURE::Facts &facts = layer.facts;
  const Flag locked = facts.locked || facts.clear || facts.paint || facts.place;
  const Float signs = Float(locked) + Float(!layer.effects.empty());
  const Float list = GUI::GET::measured(page, LAYERS::LIST).w;
  return list - west - ::INK - LAYERS::EAST - signs * LAYERS::SIGN;
}

auto dressed(const PICTURE::Picture &picture, const Layer &layer)
  -> STRING::Hot {
  if (LAYERS::lifted(layer.number)) return "layer.carried";
  return PICTURE::TREE::shown(picture, layer) ? "layer.name" : "layer.hidden";
}

}  // namespace

void PHOTO::VIEWS::LAYERS::titled(
  GUI::Handle page, const String &row, const PICTURE::Picture &picture,
  const PICTURE::Layer &layer, Float west) {
  const String &name = layer.facts.name;
  const String id = row + ".name";
  const String shown = ::fitted(name, ::wide(page, layer, west));
  const Flag under = layer.number == named();
  GUI::set(page, id.c_str(), GUI::Position{west + ::INK, ::NAME});
  GUI::set(page, id.c_str(), GUI::Style{::dressed(picture, layer)});
  GUI::set(page, id.c_str(), GUI::Text{under ? String() : shown});
  GUI::TIP::note(page, row.c_str(), shown == name ? "" : name);
}
