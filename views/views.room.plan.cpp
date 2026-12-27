// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.room.hpp"

#include <algorithm>

namespace {
using namespace PHOTO::VIEWS::ROOM;

constexpr Float TOP = 76.0f, UNDER = 40.0f;
constexpr Float DEEP = 32.0f, WORDS = 496.0f;
constexpr Float FIND = 200.0f, LENS = 32.0f;
constexpr Float DOORS = 212.0f, FEW = 104.0f;
constexpr Float BAND = 184.0f;
constexpr Float ROOMY = 1120.0f, SMALL = 950.0f, LEAST = 840.0f;
constexpr Float ONE = 36.0f, TWO = 68.0f, STRIP = 591.0f;
constexpr Float VAST = 1600.0f, WIDER = 296.0f, PICTURE = 320.0f;

void banded(Plan &plan, Float wide) {
  const Float doors = wide < SMALL ? FEW : DOORS;
  plan.doors = {wide - BAND - doors, 4.0f, doors, DEEP};
  const Float words = std::min(plan.doors.x - 2 * AIR, WORDS);
  plan.words = {AIR, 6.0f, std::max(words, 0.0f), 28.0f};
  if (wide < LEAST) return;
  const Float find = wide < ROOMY ? LENS : FIND;
  plan.find = {WORDS + 2 * AIR, 8.0f, find, 24.0f};
}

auto side(Float wide, Float west, Float wanted) -> Float {
  const Float own = wide < VAST ? NARROWEST : WIDER;
  const Float side =
    wanted > 0.0f ? std::clamp(wanted, NARROWEST, WIDEST) : own;
  const Float most = wide - 2 * AIR - west - PICTURE;
  return most < NARROWEST ? 0.0f : std::min(side, most);
}

void paneled(Plan &plan, const Box &window, Float wanted) {
  const Float deep = std::max(window.h - TOP - AIR, 0.0f);
  const Float foot = std::max(window.h - AIR - FOOT, TOP);
  plan.strips = deep < STRIP ? 2 : 1;
  plan.options = {AIR, UNDER, std::max(window.w - 2 * AIR, 0.0f), DEEP};
  plan.strip = {AIR, TOP, plan.strips == 2 ? TWO : ONE, deep};
  const Float west = plan.strip.x + plan.strip.w + AIR;
  const Float wide = side(window.w, west, wanted);
  if (wide > 0.0f) plan.column = {window.w - AIR - wide, TOP, wide, deep};
  const Float east = window.w - AIR - (wide > 0.0f ? wide + AIR : 0.0f);
  plan.regions = {west, TOP, std::max(east - west, 0.0f), foot - TOP};
  plan.foot = {west, foot, plan.regions.w, FOOT};
}

}  // namespace

auto PHOTO::VIEWS::ROOM::plan(const Box &window, const Kept &kept) -> Plan {
  Plan plan;
  if (kept.mode < ALONE) ::banded(plan, window.w);
  const Float deep = std::max(window.h - UNDER, 0.0f);
  plan.headed = kept.mode == NORMAL;
  if (kept.mode >= ALONE)
    plan.regions = {0.0f, 0.0f, window.w, window.h};
  else if (kept.mode == WORDED)
    plan.regions = {0.0f, UNDER, window.w, deep};
  else if (kept.bare)
    plan.regions = {
      AIR, UNDER, std::max(window.w - 2 * AIR, 0.0f),
      std::max(deep - AIR, 0.0f)};
  else
    ::paneled(plan, window, kept.column);
  return plan;
}
