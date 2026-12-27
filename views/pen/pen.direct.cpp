// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "pen.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PEN::act;
using PRESS::Pull;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace POINTS = TOOLS::DIRECT;

constexpr double TENTH = 10;

auto wants(const Pull &pull) -> Flag {
  return std::string_view(PEN::hand()) == PEN::DIRECT && !pull.control &&
         !ROSTER::GET::lent();
}

auto taken(const Pull &pull) -> Flag {
  return POINTS::pressed(
    act().hand, PEN::placed(pull.from), PEN::within(pull.region), pull.shift);
}

void begun(const Pull &pull) {
  PEN::follow();
  PEN::Act &now = act();
  if (now.document != pull.document || now.due || now.shown) return;
  Flag held = ::taken(pull);
  if (const Whole other = held ? 0 : PEN::under(pull);
      other != 0 && other != now.layer) {
    DOCUMENTS::aim(pull.document, other);
    PEN::follow();
    held = ::taken(pull);
  }
  now.start = now.hand;
  now.pulls = true;
  now.framing = !held;
  now.from = now.to = PEN::placed(pull.from);
}

void moved(const Pull &pull) {
  PEN::Act &now = act();
  const double fine = now.start.held ? ::TENTH : 1;
  const auto settled = [fine](Float to, Float from) {
    return std::round(double(to - from) * fine) / fine;
  };
  const PATH::Path before = now.hand.path;
  now.hand.path = POINTS::moved(
    now.start,
    {settled(pull.to.x, pull.from.x), settled(pull.to.y, pull.from.y)},
    pull.now.alt);
  if (now.hand.path != before) PEN::change("act.points");
}

void turned(const Pull &pull) {
  if (pull.opened) ::begun(pull);
  PEN::Act &now = act();
  if (!now.pulls) return;
  if (now.framing) now.to = PEN::placed(pull.to);
  if (pull.dragged && !now.framing) ::moved(pull);
  if (!pull.closed) return;
  if (now.framing) POINTS::framed(now.hand, now.from, now.to, pull.shift);
  now.pulls = now.framing = false;
}

const Flag filed = PRESS::offer(
  {.name = PEN::DIRECT,
   .rank = PRESS::TOOL,
   .wants = ::wants,
   .turn = ::turned,
   .drop = PEN::drop});

}  // namespace
