// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>
#include <utility>

#include "transform.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using TRANSFORM::act;
namespace NATIVE = INPUT::KEYS;
namespace DOCUMENTS = SESSION::DOCUMENTS;

constexpr Whole ARROWS = 35;
constexpr double LONG = 10;

auto walked(Vector<TRANSFORM::Box> &from, Vector<TRANSFORM::Box> &to) -> Flag {
  if (from.empty()) return false;
  to.push_back(std::exchange(act().box, from.back()));
  from.pop_back();
  return true;
}

auto heard(const KEYS::Chord &struck, Flag) -> HEARING::Answer {
  if (struck.action < NATIVE::LEFT || struck.action > NATIVE::DOWN)
    return HEARING::PASSED;
  if (!TRANSFORM::ready() || act().pulled) return HEARING::PASSED;
  const double by = struck.shift ? ::LONG : 1;
  PICTURE::Spot way;
  if (struck.action == NATIVE::LEFT) way.x = -by;
  if (struck.action == NATIVE::RIGHT) way.x = by;
  if (struck.action == NATIVE::UP) way.y = -by;
  if (struck.action == NATIVE::DOWN) way.y = by;
  TRANSFORM::change(
    TOOLS::HANDLES::pulled(
      act().box, TOOLS::HANDLES::INSIDE, act().mode, {}, way, {}));
  return HEARING::TAKEN;
}

void closed(Whole document) {
  if (document == act().document) TRANSFORM::clear();
}

void left() {
  const Flag moved =
    act().ready && act().box.corners != act().start.corners;
  if (TRANSFORM::apply() && moved)
    FOOT::note(FOOT::TOLD, "transform.applied");
}

const Flag filed =
  STEPS::offer(
    STEPS::Step{
      .name = TRANSFORM::NAME,
      .rank = STEPS::ACT,
      .escape = TRANSFORM::cancel,
      .enter = TRANSFORM::apply,
      .stands = [] { return act().document != 0; },
      .undo = TRANSFORM::back,
      .redo = TRANSFORM::forth,
      .redoable = [] { return !act().future.empty(); },
      .undoable = [] { return !act().past.empty(); }}) &&
  HEARING::offer(
    HEARING::Gate{
      .name = TRANSFORM::NAME, .rank = ::ARROWS, .hear = ::heard}) &&
  ROSTER::offer(
    ROSTER::Hearer{
      .name = TRANSFORM::NAME,
      .turned = [](STRING::Hot, STRING::Hot) { ::left(); }}) &&
  DOCUMENTS::offer(
    {.name = TRANSFORM::NAME,
     .aimed = [](Whole) { ::left(); },
     .fronted =
       [](Whole front) {
         if (front != act().document) ::left();
       },
     .closed = ::closed});

}  // namespace

void PHOTO::VIEWS::TRANSFORM::change(const Box &box) {
  Act &now = act();
  if (box.corners == now.box.corners && box.middle == now.box.middle) return;
  now.past.push_back(std::exchange(now.box, box));
  now.future.clear();
}

auto PHOTO::VIEWS::TRANSFORM::back() -> Flag {
  static_cast<void>(::walked(act().past, act().future));
  return act().document != 0;
}

auto PHOTO::VIEWS::TRANSFORM::forth() -> Flag {
  return ::walked(act().future, act().past);
}
