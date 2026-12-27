// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>

#include "../../disk.hpp"
#include "crop.pull.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using VIEWS::CROP::act;
using VIEWS::CROP::pull;
namespace HANDS = TOOLS::HANDLES;

constexpr Float TWICE = 0.4f;

auto wants(const PRESS::Pull &press) -> Flag {
  return VIEWS::CROP::free() && press.document == act().document;
}

void begun(const PRESS::Pull &press) {
  pull() = {
    .stands = true,
    .from = act().now,
    .part = VIEWS::CROP::grip(press.region, press.from),
    .rules = press.control,
    .unit = HANDLES::unit(press.region),
    .clicked = pull().clicked};
  pull().draws = pull().part == HANDS::INSIDE && VIEWS::CROP::draws();
}

void dropped() {
  if (act().pulled) act().now = pull().from;
  act().pulled = act().ruled = pull().stands = false;
}

void clicked() {
  const Float now = DISK::GET::clock();
  const Flag inside = pull().part == HANDS::INSIDE && !pull().draws;
  const Flag again =
    inside && pull().clicked >= 0 && now - pull().clicked < ::TWICE;
  pull().clicked = inside && !again ? now : -1.0f;
  if (again) static_cast<void>(VIEWS::CROP::apply());
}

void turned(const PRESS::Pull &press) {
  if (FRAMING::GET::working()) return;
  if (press.opened) ::begun(press);
  if (!pull().stands) return;
  if (press.dragged) {
    act().pulled = true;
    act().ruled = pull().rules;
    act().from = VIEWS::CROP::spot(press.from);
    act().to = VIEWS::CROP::spot(press.to);
    if (!pull().rules) act().now = VIEWS::CROP::made(press);
  }
  if (!press.closed) return;
  if (!press.dragged) return ::clicked(), ::dropped();
  const VIEWS::CROP::Stand stand =
    pull().rules ? VIEWS::CROP::levelled(press) : act().now;
  ::dropped();
  VIEWS::CROP::change(stand);
}

const Flag filed = PRESS::offer(
  {.name = VIEWS::CROP::NAME,
   .rank = PRESS::FRAME,
   .wants = ::wants,
   .turn = ::turned,
   .drop = ::dropped});

}  // namespace

auto PHOTO::VIEWS::CROP::pull() -> Pull & {
  static Pull one;
  return one;
}
