// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../views.snap.hpp"
#include "pen.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PEN::act;
using PRESS::Pull;
namespace POINTS = TOOLS::PEN;

auto wants(const Pull &pull) -> Flag {
  return std::string_view(PEN::hand()) == PEN::PEN && !pull.control &&
         !ROSTER::GET::lent();
}

auto joins() -> Flag {
  if (PEN::shapes() || !act().read) return false;
  const RECIPE::VECTOR::Look look = RECIPE::VECTOR::look(*act().read);
  return act().read->name == RECIPE::FIGURE::PATH && look.fill.alpha == 0 &&
         look.ink.alpha == 0;
}

auto named(POINTS::Deed deed) -> STRING::Hot {
  switch (deed) {
    case POINTS::SPLIT:
      return "act.points.add";
    case POINTS::PARTED:
      return "act.points.remove";
    case POINTS::BENT:
      return "act.points";
    default:
      return "tool.pen";
  }
}

void begun(const Pull &pull) {
  PEN::follow();
  PEN::Act &now = act();
  if (now.document != pull.document || now.due || now.shown) return;
  const PATH::Point at = PEN::placed(SNAP::at(pull.region, pull.from));
  const PATH::Point bare = PEN::placed(pull.from);
  const double within = PEN::within(pull.region);
  const POINTS::Chord chord{pull.shift, pull.alt};
  const POINTS::Deed deed = POINTS::deed(now.hand, bare, within, chord);
  if (deed == POINTS::BEGUN && !::joins())
    now = {.document = pull.document, .fresh = true};
  const Flag lays = deed == POINTS::BEGUN || deed == POINTS::ADDED;
  const PATH::Path before = now.hand.path;
  POINTS::pressed(now.hand, lays ? at : bare, within, chord);
  now.pulls = true;
  now.act = ::named(deed);
  if (now.hand.path != before) PEN::change(now.act);
}

void turned(const Pull &pull) {
  if (pull.opened) ::begun(pull);
  PEN::Act &now = act();
  if (!now.pulls) return;
  if (pull.dragged && now.hand.held) {
    const PATH::Path before = now.hand.path;
    POINTS::pulled(
      now.hand, PEN::placed(pull.to), {pull.now.shift, pull.now.alt});
    if (now.hand.path != before) PEN::change(now.act);
  }
  if (!pull.closed) return;
  now.pulls = false;
  now.hand.held.reset();
  if (PEN::waits()) now.due = false;
}

const Flag filed = PRESS::offer(
  {.name = PEN::PEN,
   .rank = PRESS::TOOL,
   .wants = ::wants,
   .turn = ::turned,
   .drop = PEN::drop});

}  // namespace
