// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include "stroke.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PRESS::Pull;
using STROKE::act;

constexpr Float LONGEST = 0.05f;
constexpr Float FED = 1.0f / 60.0f;

auto wants(const Pull &pull) -> Flag {
  const STROKE::Way *way = STROKE::way(ROSTER::GET::hand().name);
  return way != nullptr && (!pull.alt || way->alt) && act().document == 0;
}

void begun(const Pull &pull) {
  act() = {
    .document = pull.document,
    .region = pull.region,
    .way = *STROKE::way(ROSTER::GET::hand().name),
    .shift = pull.shift,
    .alt = pull.alt,
    .samples = {{pull.from, 0, pull.shift}},
    .hold = {.from = pull.from},
    .at = pull.from};
  STROKE::told() = {};
}

void turned(const Pull &pull) {
  if (pull.opened) ::begun(pull);
  if (act().document == 0) return;
  const Float seconds =
    PRESS::GET::fed() ? ::FED : std::min(VIEWS::GET::seconds(), ::LONGEST);
  act().samples.push_back({pull.to, seconds, pull.now.shift});
  act().released = pull.closed;
}

auto waits() -> Flag { return act().document != 0 && act().released; }

const Flag filed = PRESS::offer(
                     {.name = "stroke",
                      .rank = PRESS::TOOL,
                      .wants = ::wants,
                      .turn = ::turned,
                      .drop = [] { static_cast<void>(STROKE::drop()); }}) &&
                   STEPS::offer(
                     STEPS::Step{
                       .name = "stroke",
                       .rank = STEPS::PULL,
                       .escape = [] { return ::waits() && STROKE::drop(); },
                       .stands = ::waits,
                       .ends = true});

}  // namespace

auto PHOTO::VIEWS::STROKE::act() -> Act & {
  static Act one;
  return one;
}

auto PHOTO::VIEWS::STROKE::told() -> Told & {
  static Told last;
  return last;
}

auto PHOTO::VIEWS::STROKE::drop() -> Flag {
  const Act last = std::exchange(act(), {});
  if (last.opened) static_cast<void>(TRIAL::drop());
  return last.document != 0;
}

auto PHOTO::VIEWS::STROKE::GET::standing() -> Flag {
  return act().document != 0;
}

auto PHOTO::VIEWS::STROKE::GET::told() -> const Told & {
  return STROKE::told();
}
