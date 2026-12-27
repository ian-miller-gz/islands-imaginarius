// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../session.hpp"
#include "../../work.hpp"
#include "posed.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using POSED::state;
using TOOLS::POSE::Held;

constexpr STRING::Hot NOTHING = "note.nothing", NOTE = "note.moving";
constexpr Whole LIVE = 36;

auto bare(const Held &held) -> Flag {
  return held.taking != TOOLS::POSE::OUTLINE &&
         held.box.to.x <= held.box.from.x;
}

auto taken(Held held) -> Flag {
  if (::bare(held)) FOOT::note(FOOT::TOLD, ::NOTHING);
  if (::bare(held)) return false;
  state().held = std::make_shared<Held>(std::move(held));
  return true;
}

auto cost() -> Whole {
  const PICTURE::Picture &before = state().before;
  if (state().taking == TOOLS::POSE::LOOSE)
    return PICTURE::PIECE::reached(*before.piece, before.size).size();
  if (state().taking != TOOLS::POSE::CHOSEN) return 0;
  return PICTURE::met(before.size, PICTURE::box(*before.selection)).size();
}

struct Taking {
  PICTURE::Picture before;
  TOOLS::POSE::Wish wish;
  Held held;
};

auto job(const std::shared_ptr<int> &name) -> WORK::Job {
  const auto work =
    std::make_shared<Taking>(Taking{state().before, state().wish, {}});
  const auto drop = [name] {
    if (state().work != name) return;
    state().work = nullptr;
    static_cast<void>(POSED::drop());
  };
  return {
    .turn =
      [work] {
        COMPOSITE::Levels levels;
        levels.pictures.front() = work->before;
        work->held = TOOLS::POSE::held(
          work->before, levels, work->wish, WORK::ACTS::share);
        return true;
      },
    .land =
      [work, name, drop] {
        if (state().work != name) return;
        if (!::taken(std::move(work->held))) return drop();
        state().work = nullptr;
      },
    .drop = drop};
}

}  // namespace

auto PHOTO::VIEWS::POSED::take() -> Flag {
  Standing &now = state();
  if (::cost() > ::LIVE) {
    now.work = std::make_shared<int>();
    return WORK::ACTS::ask({now.document, ::NOTE, ::job(now.work)});
  }
  return ::taken(
    POSE::held(
      now.before, SURFACE::GET::levels(now.document), now.wish,
      WORK::CREW::share(0.0f)));
}
