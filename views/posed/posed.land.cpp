// SPDX-License-Identifier: AGPL-3.0-or-later
#include <atomic>
#include <utility>

#include "../../session.hpp"
#include "../../work.hpp"
#include "posed.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using POSED::state;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace POSE = TOOLS::POSE;

constexpr STRING::Hot NOTE = "note.moving";
constexpr Whole LIVE = 400;

void applied(PICTURE::Edit edit) {
  state().landed = true;
  if (TOOLS::VECTOR::flattened(edit)) FOOT::note(FOOT::TOLD, "note.pixels");
  static_cast<void>(DOCUMENTS::apply(state().document, std::move(edit)));
}

auto told(Flag &whole) -> WORK::Share {
  return [&whole](Whole parts, const WORK::Part &part) {
    std::atomic<Whole> made{0};
    whole = WORK::ACTS::share(
              parts,
              [&](Whole one) {
                if (!part(one)) return false;
                WORK::ACTS::tell(Float(++made) / Float(parts));
                return true;
              }) &&
            whole;
    return whole;
  };
}

struct Landing {
  POSE::Held held;
  POSE::Lie lie;
  String act;
  PICTURE::Edit edit;
};

auto job(const std::shared_ptr<int> &name) -> WORK::Job {
  const auto work = std::make_shared<Landing>(
    Landing{*state().held, POSED::lying(), state().act, {}});
  return {
    .turn =
      [work] {
        Flag whole = true;
        work->edit =
          POSE::landed(work->held, work->lie, work->act, ::told(whole));
        return whole;
      },
    .land =
      [work, name] {
        if (state().work != name) return;
        state().work = nullptr;
        ::applied(std::move(work->edit));
      },
    .drop =
      [name] {
        if (state().work != name) return;
        state().work = nullptr;
        static_cast<void>(POSED::drop());
      }};
}

auto live(const POSE::Held &held, const POSE::Lie &lie) -> Flag {
  const Whole tiles = PICTURE::met(held.before.size, lie.within).size();
  return lie.by && held.layers.size() * tiles <= ::LIVE;
}

}  // namespace

void PHOTO::VIEWS::POSED::finish(Flag now) {
  Standing &one = state();
  if (!one.landing || one.landed || one.work || !one.held) return;
  const POSE::Lie lie = lying();
  const Flag still = lie.by && *lie.by == PICTURE::Cell{} && !one.wish.copy;
  if (still) return void(drop());
  const Flag pixels = one.taking == POSE::CHOSEN || one.taking == POSE::LOOSE;
  if (one.loose && pixels && lie.by)
    return ::applied(POSE::loose(*one.held, *lie.by, one.act));
  if (now || ::live(*one.held, lie))
    return ::applied(
      POSE::landed(*one.held, lie, one.act, WORK::CREW::share(0.0f)));
  one.work = std::make_shared<int>();
  if (!WORK::ACTS::ask({one.document, ::NOTE, ::job(one.work)}))
    one.work = nullptr;
}
