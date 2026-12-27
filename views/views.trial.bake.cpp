// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <chrono>
#include <utility>

#include "../work.hpp"
#include "views.frame.hpp"
#include "views.trial.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using TRIAL::Bake;
using TRIAL::state;
using Clock = std::chrono::steady_clock;

constexpr Float QUICK = 0.008f;
constexpr Float SLOW = 0.1f;

WORK::Desk desk{true};
struct Making {
  Bake bake;
  Clock::time_point since;
  Float guess = 0.0f;
};
Making making;

auto tiles(const Bake &bake) -> Whole {
  const PICTURE::Size size =
    COMPOSITE::halved(state().before.size, bake.part.level);
  return std::max<Whole>(PICTURE::met(size, bake.part.window).size(), 1);
}

void ended(const Making &made) {
  const std::chrono::duration<Float> spent = Clock::now() - made.since;
  if (!state().want) return;
  TRIAL::learn(spent.count() / Float(::tiles(made.bake)));
  TRIAL::laid(made.bake);
}

auto levelled(BAKE::Want want, Whole level) -> BAKE::Want {
  if (!want.under || level == 0) return want;
  auto under = std::make_shared<COMPOSITE::Levels>();
  under->pictures.front() = want.under->pictures[level];
  want.under = std::move(under);
  return want;
}

auto job(const std::shared_ptr<BAKE::Work> &work) -> WORK::Job {
  return {
    .turn =
      [work] {
        return WORK::share(::desk, BAKE::parts(*work), [work](Whole part) {
          return BAKE::turn(*work, part);
        });
      },
    .land = [] { ::ended(std::exchange(::making, {})); },
    .drop = [] { ::making = {}; }};
}

const Flag filed = VIEWS::offer(
  Turn{.name = TRIAL::NAME, .stage = HEAD, .turn = [] { WORK::turn(::desk); }});

}  // namespace

void PHOTO::VIEWS::TRIAL::begin(Bake bake) {
  const Whole level = bake.part.level;
  const COMPOSITE::Levels *levels = SURFACE::followed(state().document, level);
  if (levels == nullptr) return;
  bake.work = BAKE::begin(
    levels->pictures[level], ::levelled(*state().want, level),
    &bake.part.window);
  const Float guess = rate() * Float(::tiles(bake));
  const std::shared_ptr<BAKE::Work> work = bake.work;
  ::making = {std::move(bake), Clock::now(), guess};
  if (guess <= ::QUICK) {
    WORK::CREW::run(BAKE::parts(*work), [&](Whole part) {
      while (!BAKE::turn(*work, part)) continue;
    });
    return ::ended(std::exchange(::making, {}));
  }
  WORK::ask(::desk, ::job(work));
  WORK::turn(::desk);
}

auto PHOTO::VIEWS::TRIAL::busy() -> Flag {
  if (!WORK::GET::busy(::desk)) return false;
  if (::making.bake.asked != state().asked && ::making.guess > ::SLOW) halt();
  return true;
}

void PHOTO::VIEWS::TRIAL::close() {
  static_cast<void>(drop());
  WORK::close(::desk);
}

void PHOTO::VIEWS::TRIAL::halt() { static_cast<void>(WORK::halt(::desk)); }
