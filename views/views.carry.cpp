// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include <island/window/backend.hpp>

#include "views.carry.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using CARRY::Rack;
using TOOLS::CARRY::Point;
using TOOLS::CARRY::Slot;

constexpr Float THICK = 2.0f;

struct Carried {
  GUI::Handle document = GUI::NONE;
  STRING::Hot line = "";
  TOOLS::CARRY::Pace pace;
  Whole gap = 0;
  Flag going = false, lined = false;
};
Carried carried;

void laid(const Rack &rack, const Slot &line) {
  const auto [x, y] = GUI::GET::origin(rack.document, rack.list);
  const auto [west, north] = GUI::GET::position(rack.document, rack.list);
  GUI::set(rack.document, rack.line, GUI::Visibility{::carried.lined});
  if (!::carried.lined) return;
  GUI::set(
    rack.document, rack.line,
    GUI::Position{line.x - x + west, line.y - y + north});
  GUI::set(rack.document, rack.line, GUI::Extent{line.w, line.h});
}

void moved(const Rack &rack, Point at) {
  const Whole first = CARRY::followed(rack, ::carried.pace, at);
  const Vector<Slot> places = CARRY::slots(rack, first);
  const Whole gap = TOOLS::CARRY::gap(places, at, rack.flow);
  ::carried.gap = first * rack.across + gap;
  ::carried.lined = rack.copy || TOOLS::CARRY::stirs(rack.from, ::carried.gap);
  ::laid(rack, TOOLS::CARRY::line(places, gap, rack.flow, ::THICK, at));
}

}  // namespace

auto PHOTO::VIEWS::CARRY::turn(const Rack &rack, GUI::Position from) -> Drop {
  const auto [x, y] = GUI::GET::spot(rack.document);
  if (!::carried.going) {
    if (!TOOLS::CARRY::begun({from.x, from.y}, {x, y})) return {};
    ::carried = {.document = rack.document, .line = rack.line, .going = true};
  }
  ::moved(rack, {x, y});
  GUI::wear(rack.document, WINDOW::MOVE);
  const Drop drop = {::carried.gap, rack.closed && ::carried.lined};
  if (rack.closed) CARRY::drop();
  return drop;
}

void PHOTO::VIEWS::CARRY::drop() {
  const Carried last = std::exchange(::carried, {});
  if (last.going) GUI::set(last.document, last.line, GUI::Visibility{false});
}

auto PHOTO::VIEWS::CARRY::GET::carrying() -> Flag { return ::carried.going; }

auto PHOTO::VIEWS::CARRY::GET::gap() -> Whole { return ::carried.gap; }

auto PHOTO::VIEWS::CARRY::GET::lined() -> Flag { return ::carried.lined; }
