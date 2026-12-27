// SPDX-License-Identifier: AGPL-3.0-or-later
#include <format>

#include "../../session.hpp"
#include "../../text.hpp"
#include "../../tools.hpp"
#include "strip.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace SLOTS = PHOTO::TOOLS::SLOTS;

constexpr STRING::Hot COLOURS = "strip.colours";
constexpr Whole RULES = 3;
constexpr Float ONE = 1.0f, TWO = 17.0f;

struct Worn {
  GUI::Handle page = GUI::NONE;
  Whole generation = 0, hand = NONE, strips = 0;
  Vector<Whole> shown;
  Flag idle = false;
  auto operator==(const Worn &) const -> Flag = default;
};
Worn worn;

auto wanted(GUI::Handle page) -> Worn {
  Worn now = {
    page,
    GUI::GET::generation(page),
    ROSTER::GET::place(),
    ROOM::GET::plan().strips,
    {},
    SESSION::DOCUMENTS::GET::front() == 0};
  const Vector<SLOTS::Seat> seats = ROSTER::GET::seats();
  for (Whole slot = 0; slot < SLOTS::COUNT; ++slot)
    now.shown.push_back(SLOTS::shown(seats, now.hand, slot));
  return now;
}

void button(GUI::Handle page, Whole slot, const Worn &now) {
  const Whole shown = now.shown[slot];
  const String id = STRIP::button(slot);
  GUI::set(page, id.c_str(), GUI::Visibility{shown != NONE});
  if (shown == NONE) return;
  const ROSTER::Tool &tool = ROSTER::GET::tools()[shown];
  const String mark =
    String("mark.") + (*tool.mark == '\0' ? tool.name : tool.mark);
  const Flag more = SLOTS::members(ROSTER::GET::seats(), slot).size() > 1;
  STRIP::style(page, id, shown == now.hand, now.idle);
  GUI::set(page, (id + ".mark").c_str(), GUI::Image{mark.c_str()});
  GUI::set(page, (id + ".more").c_str(), GUI::Visibility{more});
  GUI::set(page, (id + ".hint").c_str(), GUI::Text{STRIP::hint(tool, more)});
}

void ruled(GUI::Handle page, const Vector<Float> &rules, Float wide) {
  for (Whole rule = 0; rule < ::RULES; ++rule) {
    const String id = std::format("strip.rule.{}", rule);
    GUI::set(page, id.c_str(), GUI::Visibility{rule < rules.size()});
    if (rule >= rules.size()) continue;
    GUI::set(page, id.c_str(), GUI::Position{SLOTS::EDGE, rules[rule]});
    GUI::set(page, id.c_str(), GUI::Extent{wide - 2 * SLOTS::EDGE, 0.5f});
  }
}

void placed(GUI::Handle page, const Worn &now) {
  Vector<Whole> filled;
  for (Whole slot = 0; slot < now.shown.size(); ++slot)
    if (now.shown[slot] != NONE) filled.push_back(slot);
  const SLOTS::Laid laid = SLOTS::laid(filled, now.strips);
  for (Whole at = 0; at < filled.size(); ++at) {
    const auto &[x, y] = laid.places[at];
    GUI::set(page, STRIP::button(filled[at]).c_str(), GUI::Position{x, y});
  }
  ::ruled(page, laid.rules, ROOM::GET::plan().strip.w);
  const Float across = now.strips > 1 ? ::TWO : ::ONE;
  GUI::set(page, ::COLOURS, GUI::Position{across, laid.deep + SLOTS::GAP});
}

}  // namespace

void PHOTO::VIEWS::STRIP::dress(GUI::Handle page) {
  const Worn now = ::wanted(page);
  if (now == ::worn) return;
  ::worn = now;
  ::placed(page, now);
  for (Whole slot = 0; slot < now.shown.size(); ++slot)
    ::button(page, slot, now);
}
