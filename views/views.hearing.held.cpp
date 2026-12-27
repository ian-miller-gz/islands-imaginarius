// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../session.hpp"
#include "views.foot.hpp"
#include "views.frame.hpp"
#include "views.hearing.struck.hpp"
#include "views.steps.hpp"
#include "views.surface.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using HEARING::Struck;

constexpr STRING::Hot NAME = "awaited";
constexpr STRING::Hot BUSY = "note.busy";

struct Kept {
  Struck struck;
  String view;
  Whole document = 0;
};
Vector<Kept> kept;

auto front() -> Whole { return SESSION::DOCUMENTS::GET::front(); }

auto ending() -> Flag {
  if (STEPS::GET::standing()) return STEPS::GET::ending();
  return *SURFACE::GET::trial(::front()) != '\0';
}

auto dropped() -> Flag { return !std::exchange(::kept, {}).empty(); }

void acted(const Kept &key) {
  if (!key.view.empty() && HEARING::acted(key.struck, key.view)) return;
  static_cast<void>(HEARING::acted(key.struck, ""));
}

void turned() {
  if (::kept.empty() || ::ending()) return;
  if (::kept.front().document != ::front()) return void(::dropped());
  if (STEPS::GET::standing()) {
    static_cast<void>(::dropped());
    return FOOT::note(FOOT::TOLD, ::BUSY);
  }
  const Kept next = std::move(::kept.front());
  ::kept.erase(::kept.begin());
  ::acted(next);
}

const Flag filed =
  VIEWS::offer(Turn{.name = ::NAME, .stage = TURN, .turn = ::turned}) &&
  STEPS::offer(
    STEPS::Step{
      .name = ::NAME, .rank = STEPS::PULL, .escape = ::dropped});

}  // namespace

auto PHOTO::VIEWS::HEARING::held(const Struck &struck, std::string_view view)
  -> Flag {
  if (!::ending()) return false;
  if (!struck.repeated)
    ::kept.push_back({struck, String(view), ::front()});
  return true;
}
