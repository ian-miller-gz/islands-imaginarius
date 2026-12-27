// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include "../../work.hpp"
#include "liquify.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using LIQUIFY::act;
namespace NETS = LIQUIFY::NETS;

constexpr Float LONGEST = 0.05f;
constexpr Float FED = 1.0f / 60.0f;

auto wants(const PRESS::Pull &press) -> Flag {
  return act().document != 0 && press.document == act().document;
}

void turned(const PRESS::Pull &press) {
  if (!LIQUIFY::GET::standing()) return;
  const WORK::Share share = WORK::CREW::share(0.0f);
  if (press.opened)
    NETS::press(act().net, LIQUIFY::tip(press.alt), press.from, share);
  const Float seconds =
    PRESS::GET::fed() ? ::FED : std::min(VIEWS::GET::seconds(), ::LONGEST);
  NETS::pull(act().net, press.to, seconds, share);
  if (press.closed) NETS::lift(act().net);
}

const Flag filed = PRESS::offer(
  {.name = LIQUIFY::NAME,
   .rank = PRESS::FRAME,
   .wants = ::wants,
   .turn = ::turned,
   .drop = [] { NETS::drop(act().net); }});

}  // namespace

void PHOTO::VIEWS::LIQUIFY::pull(
  VIEWPORT::Point from, VIEWPORT::Point to, Float seconds) {
  if (!GET::standing()) return;
  const WORK::Share share = WORK::CREW::share(0.0f);
  NETS::press(act().net, tip(false), from, share);
  NETS::pull(act().net, to, 0, share);
  for (Float left = seconds; left > 0; left -= ::FED)
    NETS::pull(act().net, to, std::min(left, ::FED), share);
  NETS::lift(act().net);
}
