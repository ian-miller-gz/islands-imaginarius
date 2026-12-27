// SPDX-License-Identifier: AGPL-3.0-or-later
#include "shape.grip.hpp"

#include <utility>

#include "../../session.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PRESS::Pull;
using SHAPE::handle;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace RESHAPE = SHAPE::RESHAPE;

constexpr STRING::Hot NAME = "shape.grip";
constexpr Whole DRAWN = 106;

auto wants(const Pull &pull) -> Flag {
  if (pull.control || handle().document != 0) return false;
  const PICTURE::Rule rule = SHAPE::gripped(pull.document);
  if (!rule) return false;
  const RESHAPE::Grip grip = RESHAPE::grip(
    *rule, {double(pull.from.x), double(pull.from.y)},
    HANDLES::unit(pull.region));
  if (grip.hold == RESHAPE::NOTHING) return false;
  handle() = {
    .document = pull.document,
    .layer = DOCUMENTS::GET::picture(pull.document).aimed,
    .grip = grip,
    .start = rule,
    .rule = rule};
  return true;
}

void turned(const Pull &pull) {
  SHAPE::Handle &now = handle();
  if (now.document == 0) return;
  if (pull.dragged) {
    const PICTURE::Rule made = SHAPE::reshaped(now, pull);
    now.due = now.due || !(*made == *now.rule);
    now.rule = made;
  }
  now.released = pull.closed;
}

void landed() {
  const Flag same = *handle().rule == *handle().start;
  if (handle().shown) same ? VECTOR::drop() : VECTOR::land("act.shape.changed");
  handle() = {};
}

void stepped() {
  SHAPE::Handle &now = handle();
  if (now.document == 0) return;
  const Flag lost =
    !DOCUMENTS::GET::stands(now.document) ||
    DOCUMENTS::GET::picture(now.document).aimed != now.layer ||
    (now.shown && !VECTOR::GET::standing(now.document));
  if (lost) return static_cast<void>(SHAPE::loose());
  if (now.due) {
    const VECTOR::Answer answer = VECTOR::change(now.document, now.rule);
    if (answer == VECTOR::REFUSED) return static_cast<void>(SHAPE::loose());
    now.due = answer == VECTOR::WAIT;
    now.shown = now.shown || !now.due;
  }
  if (now.released && !now.due) ::landed();
}

auto waits() -> Flag { return handle().document != 0 && handle().released; }

const Flag filed =
  PRESS::offer(
    {.name = ::NAME,
     .rank = PRESS::FRAME,
     .wants = ::wants,
     .turn = ::turned,
     .drop = [] { static_cast<void>(SHAPE::loose()); }}) &&
  VIEWS::offer(
    Turn{.name = ::NAME, .stage = TURN, .rank = ::DRAWN, .turn = ::stepped}) &&
  STEPS::offer(
    {.name = ::NAME,
     .rank = STEPS::PULL,
     .escape = [] { return ::waits() && SHAPE::loose(); },
     .stands = ::waits,
     .ends = true});

}  // namespace

auto PHOTO::VIEWS::SHAPE::handle() -> Handle & {
  static Handle one;
  return one;
}

auto PHOTO::VIEWS::SHAPE::loose() -> Flag {
  const Handle last = std::exchange(handle(), {});
  if (last.shown) VECTOR::drop();
  return last.document != 0;
}
