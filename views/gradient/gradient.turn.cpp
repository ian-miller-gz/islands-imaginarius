// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../disk.hpp"
#include "../../session.hpp"
#include "gradient.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using GRADIENT::Act;
using GRADIENT::act;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr STRING::Hot NAME = "gradient.pull", LANDED = "tool.gradient";
constexpr Whole SHOWN = 105;

GRADIENT::Told last;
Float freed = 0.0f;

auto opened(Act &now) -> Flag {
  if (now.opened) return true;
  const TRIAL::Answer answer = TRIAL::open(now.document, GRADIENT::NAME);
  if (answer == TRIAL::REFUSED) now = {};
  return answer == TRIAL::OPEN && (now.opened = true);
}

void shown(Act &now) {
  const Flag apart = GRADIENT::apart(now);
  if (apart && (!now.shown || now.laid != now.ends))
    TRIAL::show(GRADIENT::wanted(now));
  else if (!apart && now.shown)
    TRIAL::rest();
  now.shown = apart;
  now.laid = now.ends;
}

void pulled() {
  Act &now = act();
  if (now.document == 0 || !::opened(now)) return;
  if (!TRIAL::GET::standing()) {
    const Flag held = !std::exchange(now, {}).released;
    return held ? static_cast<void>(PRESS::drop()) : void();
  }
  ::shown(now);
  if (!now.released) return;
  if (now.shown)
    TRIAL::land(PICTURE::LAID, ::LANDED);
  else
    static_cast<void>(TRIAL::drop());
  now = {};
}

void turned() {
  if (const Act &now = act(); now.document != 0) {
    if (!std::exchange(::last.stands, true)) ::last.frames = 0;
    ::last.ends = now.ends;
    if (!now.released) ::freed = DISK::GET::clock();
  }
  if (!::last.stands) return;
  ::pulled();
  ++::last.frames;
  ::last.seconds = DISK::GET::clock() - ::freed;
  ::last.stands = act().document != 0 || TRIAL::GET::standing();
}

void closed(Whole document) {
  if (document == act().document) static_cast<void>(GRADIENT::drop());
}

const Flag filed =
  VIEWS::offer(
    Turn{.name = ::NAME, .stage = TURN, .rank = ::SHOWN, .turn = ::turned}) &&
  DOCUMENTS::offer({.name = ::NAME, .closed = ::closed});

}  // namespace

auto PHOTO::VIEWS::GRADIENT::drop() -> Flag {
  const Act last = std::exchange(act(), {});
  if (last.opened) static_cast<void>(TRIAL::drop());
  return last.document != 0;
}

auto PHOTO::VIEWS::GRADIENT::GET::told() -> const Told & { return ::last; }
