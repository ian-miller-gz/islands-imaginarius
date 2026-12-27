// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../session.hpp"
#include "move.pull.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using MOVE::pull;
using MOVE::Pulled;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole CARRIED = 105;
constexpr STRING::Hot ACT = "act.move";

void ended() {
  if (std::exchange(pull(), {}).press.standing)
    static_cast<void>(PRESS::drop());
}

void stilled(const Pulled &now) {
  const PRESS::Pull press = now.press;
  if (!press.closed) return;
  const Flag ours = MOVE::handed() || press.control;
  pull() = {};
  if (!ours) static_cast<void>(SELECTION::still(press));
}

auto opened(Pulled &now) -> Flag {
  if (now.opened) return POSED::GET::standing() || (::ended(), false);
  if (now.wish.outline && !SELECTION::vacant(now.press.document)) return false;
  const POSED::Answer answer =
    POSED::open(now.press.document, MOVE::NAME, now.wish);
  if (answer == POSED::REFUSED) ::ended();
  return answer == POSED::OPEN && (now.opened = true);
}

void carried() {
  Pulled &now = pull();
  if (now.press.document == 0) return;
  if (!now.press.dragged) return ::stilled(now);
  if (!::opened(now)) return;
  POSED::show(MOVE::walled(now.press.document, MOVE::gone(now)));
  if (!now.press.closed) return;
  POSED::land(MOVE::act(::ACT), true);
  now = {};
}

void told(const DOCUMENTS::Told &told) {
  Pulled &now = pull();
  if (
    told.edit.kind != PICTURE::FRAMED || told.document != now.press.document ||
    !now.press.standing)
    return;
  const Integer sign = told.way == DOCUMENTS::UNDONE ? 1 : -1;
  now.from.x += sign * told.edit.corner.x;
  now.from.y += sign * told.edit.corner.y;
}

void closed(Whole document) {
  if (document == pull().press.document) static_cast<void>(MOVE::drop());
}

const Flag filed =
  VIEWS::offer(
    Turn{
      .name = MOVE::NAME,
      .stage = TURN,
      .rank = ::CARRIED,
      .turn = ::carried}) &&
  DOCUMENTS::offer({.name = "move.pull", .told = ::told, .closed = ::closed});

}  // namespace

auto PHOTO::VIEWS::MOVE::pull() -> Pulled & {
  static Pulled one;
  return one;
}

auto PHOTO::VIEWS::MOVE::drop() -> Flag {
  const Pulled last = std::exchange(pull(), {});
  if (last.opened) static_cast<void>(POSED::drop());
  return last.press.document != 0;
}
