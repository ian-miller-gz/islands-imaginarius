// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../disk.hpp"
#include "transform.pull.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using TRANSFORM::act;
using TRANSFORM::pull;
namespace HANDS = TOOLS::HANDLES;

constexpr Float TWICE = 0.5f;

auto spot(VIEWPORT::Point at) -> PICTURE::Spot {
  return {double(at.x), double(at.y)};
}

auto wants(const PRESS::Pull &press) -> Flag {
  return TRANSFORM::GET::standing(press.document);
}

void begun(const PRESS::Pull &press) {
  pull().stands = true;
  pull().from = act().box;
  pull().part = TRANSFORM::grip(press.region, press.from);
}

void clicked() {
  const Float now = DISK::GET::clock();
  const Flag again = pull().clicked >= 0 && now - pull().clicked < ::TWICE;
  const Flag inside =
    pull().part == HANDS::INSIDE || pull().part == HANDS::MIDDLE;
  pull().clicked = inside && !again ? now : -1.0f;
  if (inside && again) static_cast<void>(TRANSFORM::apply());
}

void ended() {
  const TRANSFORM::Box made = act().box;
  act().box = pull().from;
  act().pulled = false;
  TRANSFORM::change(made);
}

void turned(const PRESS::Pull &press) {
  if (press.opened) pull().stands = false, pull().waits = true;
  if (!TRANSFORM::ready()) return;
  if (std::exchange(pull().waits, false)) ::begun(press);
  if (!pull().stands) return;
  if (press.dragged) {
    act().pulled = true;
    act().box = TRANSFORM::pulled(press);
  }
  if (!press.closed) return;
  press.dragged ? ::ended() : ::clicked();
}

void dropped() {
  if (!act().pulled) return;
  act().box = pull().from;
  act().pulled = false;
}

const Flag filed = PRESS::offer(
  {.name = TRANSFORM::NAME,
   .rank = PRESS::FRAME,
   .wants = ::wants,
   .turn = ::turned,
   .drop = ::dropped});

}  // namespace

auto PHOTO::VIEWS::TRANSFORM::pull() -> Pull & {
  static Pull one;
  return one;
}

auto PHOTO::VIEWS::TRANSFORM::grip(Whole region, VIEWPORT::Point at)
  -> TOOLS::HANDLES::Part {
  const HANDS::Part part =
    HANDS::grip(act().box, ::spot(at), HANDLES::unit(region));
  const Flag turns = act().mode == HANDS::FREE || act().mode == HANDS::ROTATE;
  return part == HANDS::MIDDLE && !turns ? HANDS::INSIDE : part;
}
