// SPDX-License-Identifier: AGPL-3.0-or-later
#include <utility>

#include "../../disk.hpp"
#include "../../session.hpp"
#include "move.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
namespace DOCUMENTS = SESSION::DOCUMENTS;
namespace NATIVE = INPUT::KEYS;

constexpr STRING::Hot RUN = "move.nudge", ACT = "act.nudge";
constexpr Float PATIENCE = 1.0f;

struct Run {
  Whole document = 0;
  Float last = 0.0f;
};
Run run;

auto able(Whole document) -> Flag {
  if (document == 0) return false;
  if (MOVE::handed()) return true;
  const PICTURE::Picture &picture = DOCUMENTS::GET::picture(document);
  return SELECTION::GET::picks() && (picture.selection || picture.piece);
}

auto begun(Whole document) -> Flag {
  if (::run.document == document && POSED::GET::standing()) return true;
  const auto piece = DOCUMENTS::GET::picture(document).piece;
  const Flag outline = !MOVE::handed() && (!piece || piece->chosen);
  if (outline && !SELECTION::vacant(document)) return false;
  return POSED::open(document, ::RUN, {.outline = outline}) == POSED::OPEN;
}

void turned() {
  if (::run.document == 0) return;
  if (!POSED::GET::standing()) return void(::run = {});
  const Flag over = DISK::GET::clock() - ::run.last >= ::PATIENCE;
  if (over || FACE::GET::standing()) MOVE::settle();
}

auto steers(const KEYS::Chord &struck) -> Flag {
  const Flag arrow =
    struck.action >= NATIVE::LEFT && struck.action <= NATIVE::DOWN;
  return arrow || struck == KEYS::Chord{.code = NATIVE::ESCAPE};
}

auto heard(const KEYS::Chord &struck, Flag) -> HEARING::Answer {
  if (!::steers(struck)) MOVE::settle();
  return HEARING::PASSED;
}

const Flag filed =
  VIEWS::offer(Turn{.name = ::RUN, .stage = TURN, .turn = ::turned}) &&
  HEARING::offer(
    HEARING::Gate{.name = ::RUN, .rank = HEARING::CELL, .hear = ::heard}) &&
  DOCUMENTS::offer(
    {.name = ::RUN,
     .aimed = [](Whole) { MOVE::settle(); },
     .fronted = [](Whole) { MOVE::settle(); }});

}  // namespace

auto PHOTO::VIEWS::MOVE::nudge(PICTURE::Cell by) -> Flag {
  const Whole front = DOCUMENTS::GET::front();
  if (!::able(front)) return false;
  if (::run.document == 0 && STEPS::GET::standing()) return false;
  if (!::begun(front)) return true;
  const auto [x, y] = POSED::GET::by();
  POSED::show(walled(front, {x + by.x, y + by.y}));
  ::run = {front, DISK::GET::clock()};
  return true;
}

void PHOTO::VIEWS::MOVE::settle() {
  if (std::exchange(::run, {}).document != 0)
    static_cast<void>(POSED::settle(act(::ACT), true));
}
