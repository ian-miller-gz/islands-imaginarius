// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <chrono>
#include <string_view>
#include <utility>

#include "../../work.hpp"
#include "../views.hearing.settled.hpp"
#include "../views.trial.settled.hpp"
#include "stroke.ends.hpp"
#include "stroke.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using STROKE::Act;
using STROKE::act;
using Clock = std::chrono::steady_clock;

constexpr Float WHOLE = 1.0f;

void settled() {
  Act &now = act();
  if (now.document == 0 || !now.released || !now.opened) return;
  if (std::string_view(TRIAL::GET::whose()) != STROKE::NAME) return;
  STROKE::walk(now);
  STROKE::laid(now, ::WHOLE);
  if (now.engine.owed() != 0) return;
  STROKE::landed(now);
  TRIAL::settled();
}

const Flag filed = [] {
  HEARING::settled(::settled);
  return true;
}();

auto outside(VIEWPORT::Point end) -> Flag {
  const PICTURE::Picture &before = TRIAL::GET::before();
  if (!before.selection || before.face == PICTURE::QUICK) return false;
  if (PICTURE::coverage(*before.selection, VIEWPORT::cell(end)) != 0)
    return false;
  const Whole document = TRIAL::GET::document();
  return PICTURE::none(
    PICTURE::edit(PICTURE::LAID, before, SURFACE::GET::shown(document)));
}

auto made(const STROKE::Engine &engine, Float seconds) -> PICTURE::Picture {
  return engine.timed ? engine.timed(seconds)
                      : engine.turn(WORK::CREW::share(seconds));
}

}  // namespace

void PHOTO::VIEWS::STROKE::laid(Act &now, Float seconds) {
  const Whole owed = now.engine.owed();
  if (owed == 0) return;
  const Whole region = now.region;
  now.engine.look(
    VIEWPORT::whole(VIEWPORTS::GET::window(region), TRIAL::GET::before().size));
  const Clock::time_point from = Clock::now();
  TRIAL::show(::made(now.engine, seconds));
  const std::chrono::duration<Float, std::milli> took = Clock::now() - from;
  Told &told = STROKE::told();
  told.owed = now.engine.owed();
  told.laid += owed - told.owed;
  told.most = std::max(told.most, took.count());
  told.sum += took.count();
  ++told.frames;
}

void PHOTO::VIEWS::STROKE::landed(Act &now) {
  const Act last = std::exchange(now, {});
  STROKE::ends().insert_or_assign(last.document, last.at);
  if (::outside(last.at)) {
    static_cast<void>(TRIAL::drop());
    return FOOT::note(FOOT::TOLD, "note.outside");
  }
  if (last.way.made != nullptr) return last.way.made(last.document);
  const Flag own = std::string_view(last.engine.act).empty();
  TRIAL::land(PICTURE::LAID, own ? last.way.act : last.engine.act);
}
