// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>

#include <island/input.hpp>

#include "../../session.hpp"
#include "marquee.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using MARQUEE::act;
using MARQUEE::SELECT::held;
using PRESS::Pull;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Char SPACE = ' ';

auto wants(const Pull &) -> Flag {
  return *MARQUEE::hand() != '\0' && act().document == 0;
}

auto spot(VIEWPORT::Point at, PICTURE::Cell cell) -> PICTURE::Spot {
  const double x = double(cell.x), y = double(cell.y);
  return {
    std::clamp(double(at.x), x, x + 1), std::clamp(double(at.y), y, y + 1)};
}

void turned(const Pull &pull) {
  if (pull.opened) MARQUEE::begin(pull);
  MARQUEE::Act &now = act();
  if (now.document == 0) return;
  MARQUEE::chorded(now, pull.now);
  const Flag carries = INPUT::GET::held(Whole(::SPACE));
  const PICTURE::Cell last = now.to;
  now.to = held(VIEWPORT::cell(pull.to), MARQUEE::size());
  if (!carries && pull.dragged && MARQUEE::boxed(now.tool))
    MARQUEE::lined(now, pull);
  const PICTURE::Cell to = now.to;
  now.stale = now.stale || last != to;
  now.dragged = now.dragged || last != to;
  if (carries)
    MARQUEE::carried(now, last);
  else if (!MARQUEE::boxed(now.tool))
    MARQUEE::SELECT::went(now.path, ::spot(pull.to, to));
  now.released = pull.closed;
}

auto waits() -> Flag { return act().document != 0 && act().released; }

const Flag filed = PRESS::offer(
                     {.name = "marquee",
                      .rank = PRESS::TOOL,
                      .wants = ::wants,
                      .turn = ::turned,
                      .drop = [] { static_cast<void>(MARQUEE::drop()); }}) &&
                   STEPS::offer(
                     STEPS::Step{
                       .name = "marquee",
                       .rank = STEPS::PULL,
                       .escape = [] { return ::waits() && MARQUEE::drop(); },
                       .stands = ::waits,
                       .ends = true});

}  // namespace

void PHOTO::VIEWS::MARQUEE::begin(const PRESS::Pull &pull) {
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(pull.document);
  const Flag joins = picture.selection || picture.piece;
  act() = {
    .document = pull.document,
    .tool = hand(),
    .choice = choice(hand()),
    .join = joins ? SELECTION::join(pull) : SELECT::NEW,
    .spent = joins ? pull.now : INPUT::Chord{},
    .landed = picture.piece != nullptr};
  chorded(act(), pull.now);
  act().from = act().to = held(VIEWPORT::cell(pull.from), picture.size);
  SELECT::went(act().path, ::spot(pull.from, act().from));
}

void PHOTO::VIEWS::MARQUEE::still(const PRESS::Pull &pull) {
  if (!::wants(pull)) return;
  begin(pull);
  act().released = true;
}
