// SPDX-License-Identifier: AGPL-3.0-or-later
#include <atomic>
#include <utility>

#include "../session.hpp"
#include "../work.hpp"
#include "views.frame.hpp"
#include "views.surface.hpp"
#include "views.trial.internal.hpp"
#include "views.trial.settled.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using TRIAL::state;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NOTE = "note.applying";

Whole left = 0;

void applied(PICTURE::Kind kind, PICTURE::Picture after, const String &act) {
  TRIAL::Standing &now = state();
  now.landed = true;
  static_cast<void>(DOCUMENTS::apply(
    now.document, PICTURE::edit(kind, now.before, std::move(after), act)));
  ::left = std::exchange(now, {}).document;
}

struct Baked {
  std::shared_ptr<BAKE::Work> work;
  std::atomic<Whole> made{0};
};

auto turned(Baked &baked) -> Flag {
  const Whole parts = BAKE::parts(*baked.work);
  return WORK::ACTS::share(parts, [&baked, parts](Whole part) {
    if (!BAKE::turn(*baked.work, part)) return false;
    WORK::ACTS::tell(Float(++baked.made) / Float(parts));
    return true;
  });
}

auto job(PICTURE::Kind kind, const String &act) -> WORK::Job {
  const auto baked = std::make_shared<Baked>();
  baked->work = BAKE::begin(state().before, *state().want);
  state().work = baked->work;
  return {
    .turn = [baked] { return ::turned(*baked); },
    .land =
      [baked, kind, act] {
        if (state().work == baked->work)
          ::applied(kind, BAKE::done(*baked->work), act);
      },
    .drop =
      [baked] {
        if (state().work == baked->work) static_cast<void>(TRIAL::drop());
      }};
}

const Flag filed = VIEWS::offer(
  Turn{.name = TRIAL::NAME, .stage = AFTER, .turn = TRIAL::settled});

}  // namespace

void PHOTO::VIEWS::TRIAL::settled() {
  if (::left != 0) SURFACE::back(std::exchange(::left, 0), NAME);
}

void PHOTO::VIEWS::TRIAL::land(PICTURE::Kind kind, const String &act) {
  Standing &now = state();
  if (!GET::standing() || now.landing) return;
  if (!now.want) return ::applied(kind, now.shown, act);
  halt();
  now.landing = WORK::ACTS::ask({now.document, ::NOTE, ::job(kind, act)});
  if (!now.landing) now.work = nullptr;
}
