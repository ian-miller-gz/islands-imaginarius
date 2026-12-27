// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <string_view>
#include <utility>

#include "../../work.hpp"
#include "heal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using HEAL::mending;
using Made = std::shared_ptr<TOOLS::HEAL::Work>;

constexpr STRING::Hot HEALING = "note.healing", NOWHERE = "note.nowhere";
constexpr Integer SMALL = 160;

void landed(Whole document, const Made &work) {
  const HEAL::Mending last = std::exchange(mending(), {});
  if (TRIAL::GET::document() != document) return;
  auto picture = TOOLS::HEAL::done(*work);
  if (!picture) {
    FOOT::note(FOOT::TOLD, ::NOWHERE);
    return void(TRIAL::drop());
  }
  TRIAL::show(std::move(*picture));
  TRIAL::land(PICTURE::LAID, last.act);
}

auto job(Whole document, const Made &work) -> WORK::Job {
  return {
    .turn = [work] { return TOOLS::HEAL::turn(*work, WORK::ACTS::share); },
    .land = [document, work] { ::landed(document, work); },
    .drop =
      [document, work] {
        if (mending().work != work) return;
        mending() = {};
        if (TRIAL::GET::document() == document)
          static_cast<void>(TRIAL::drop());
      }};
}

auto small(const PICTURE::Window &box) -> Flag {
  return std::max(box.to.x - box.from.x, box.to.y - box.from.y) <= ::SMALL;
}

auto working() -> Flag { return mending().work != nullptr; }

auto withdrawn() -> Flag {
  if (!::working()) return false;
  const Whole document = TRIAL::GET::document();
  mending() = {};
  static_cast<void>(TRIAL::drop());
  static_cast<void>(WORK::ACTS::halt(document));
  return true;
}

const Flag filed = STEPS::offer(
  STEPS::Step{
    .name = "heal",
    .rank = STEPS::PULL,
    .escape = ::withdrawn,
    .stands = ::working,
    .ends = true});

}  // namespace

auto PHOTO::VIEWS::HEAL::mending() -> Mending & {
  static Mending one;
  return one;
}

void PHOTO::VIEWS::HEAL::made(Whole document) {
  Mending &now = mending();
  const PICTURE::Cover cover = TOOLS::STROKE::covered(*now.stroke);
  const PICTURE::Window box = PICTURE::box(cover);
  if (box.to.x <= box.from.x) return void(TRIAL::drop());
  const PICTURE::Picture &before = TRIAL::GET::before();
  const auto work = TOOLS::HEAL::begin(
    before, cover, TOOLS::CLONE::reader(before, now.sample), now.from,
    now.size);
  if (::small(box)) {
    while (!TOOLS::HEAL::turn(*work, WORK::CREW::share(0.0f))) {
    }
    return ::landed(document, work);
  }
  now.work = work;
  if (!WORK::ACTS::ask({document, ::HEALING, ::job(document, work)}))
    static_cast<void>(::withdrawn());
}
