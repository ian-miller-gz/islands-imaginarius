// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <format>

#include <island/splash/splash.hpp>

#include "../session.hpp"
#include "views.frame.hpp"
#include "views.room.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SESSION::VALUES::Row;

constexpr STRING::Hot NAME = "room", SIDE = "column.side";
constexpr Float UNDER = 40.0f;

ROOM::Kept kept;
ROOM::Plan plan;

void reckoned() { ::plan = ROOM::plan(ROOM::GET::window(), ::kept); }

auto got(Whole) -> String { return std::format("{}", ::kept.column); }

auto set(Whole, const String &value) -> Flag {
  const auto wide = SESSION::VALUES::held(value, 0.0f, ROOM::WIDEST);
  ::kept.column = wide.value_or(::kept.column);
  return wide.has_value();
}

void turned() {
  ::reckoned();
  SPLASH::show(::kept.mode != ROOM::ALONE);
}

const Flag filed =
  VIEWS::offer(Turn{.name = ::NAME, .stage = HEAD, .turn = ::turned}) &&
  SESSION::VALUES::offer(
    Row{.key = ::SIDE, .first = "0", .get = ::got, .set = ::set});

}  // namespace

void PHOTO::VIEWS::ROOM::hide(Flag bare) {
  ::kept.bare = bare;
  ::reckoned();
}

void PHOTO::VIEWS::ROOM::turn(Whole mode) {
  ::kept.mode = mode < MODES ? mode : Whole{NORMAL};
  ::reckoned();
}

void PHOTO::VIEWS::ROOM::widen(Float column) {
  ::kept.column = column > 0.0f ? std::clamp(column, NARROWEST, WIDEST) : 0.0f;
  ::reckoned();
}

auto PHOTO::VIEWS::ROOM::GET::plan() -> const Plan & {
  if (::plan.regions.w <= 0.0f) ::reckoned();
  return ::plan;
}

auto PHOTO::VIEWS::ROOM::GET::kept() -> const Kept & { return ::kept; }

auto PHOTO::VIEWS::ROOM::GET::top() -> Float { return plan().regions.y; }

auto PHOTO::VIEWS::ROOM::GET::under() -> Float {
  return plan().words.h > 0.0f ? ::UNDER : 0.0f;
}
