// SPDX-License-Identifier: AGPL-3.0-or-later
#include <string_view>
#include <utility>

#include "crop.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using VIEWS::CROP::act;
using VIEWS::CROP::Stand;

constexpr Whole SWAPS = 35;
constexpr Whole SHOWN = 120;

auto walked(Vector<Stand> &from, Vector<Stand> &to) -> Flag {
  if (from.empty() || FRAMING::GET::working()) return false;
  to.push_back(std::exchange(act().now, from.back()));
  from.pop_back();
  VIEWS::CROP::choice().shape = act().now.shape;
  return true;
}

auto stands() -> Flag {
  return act().document != 0 &&
         (!act().past.empty() || act().now != act().start);
}

auto heard(const KEYS::Chord &struck, Flag repeated) -> HEARING::Answer {
  const KEYS::Row swap{.chord = {.code = Whole('X')}};
  if (!VIEWS::CROP::free() || !KEYS::met(swap, struck)) return HEARING::PASSED;
  if (HEARING::GET::silent()) return HEARING::PASSED;
  if (!repeated) VIEWS::CROP::swap();
  return HEARING::TAKEN;
}

void left() {
  if (VIEWS::CROP::apply()) FOOT::note(FOOT::TOLD, "crop.applied");
}

const Flag filed =
  ROSTER::offer(
    ROSTER::Hearer{
      .name = VIEWS::CROP::NAME,
      .turned = [](STRING::Hot, STRING::Hot) { ::left(); }}) &&
  SESSION::DOCUMENTS::offer(
    {.name = "crop.left",
     .fronted =
       [](Whole front) {
         if (front != act().document) ::left();
       }}) &&
  STEPS::offer(
    STEPS::Step{
      .name = VIEWS::CROP::NAME,
      .rank = STEPS::ACT,
      .escape = VIEWS::CROP::cancel,
      .enter = VIEWS::CROP::apply,
      .stands = ::stands,
      .undo = [] { return ::walked(act().past, act().future); },
      .redo = [] { return ::walked(act().future, act().past); },
      .redoable = [] { return !act().future.empty(); },
      .undoable = [] { return !act().past.empty(); }}) &&
  HEARING::offer(
    HEARING::Gate{
      .name = VIEWS::CROP::NAME, .rank = ::SWAPS, .hear = ::heard}) &&
  VIEWS::offer(
    Turn{
      .name = VIEWS::CROP::NAME,
      .stage = TURN,
      .rank = ::SHOWN,
      .turn = VIEWS::CROP::turn});

}  // namespace

void PHOTO::VIEWS::CROP::change(const Stand &stand) {
  Act &now = act();
  if (now.document == 0 || FRAMING::GET::working() || stand == now.now) return;
  now.past.push_back(std::exchange(now.now, stand));
  now.future.clear();
  choice().shape = stand.shape;
}

void PHOTO::VIEWS::CROP::change(const Crop &crop) {
  change(followed(act().now, crop));
}
