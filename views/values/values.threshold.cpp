// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "values.histogram.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::VALUES;

constexpr STRING::Hot BOARD = "threshold.histogram", INK = "chart.tone";
constexpr Whole LIGHT = 3, LEVEL = 0;
constexpr Float FULL = 255, LEAST = 1;

struct Hold {
  Flag stands = false;
  Float beside = 0;
};
Map<String, Hold> holds;

auto turned(STRING::Hot page, STRING::Hot id, Standing &standing) -> Told {
  Hold &hold = ::holds[page];
  const CHART::Hand hand = CHART::hand(page, id);
  Float &level = standing.values[::LEVEL];
  if (hand.pressed) hold = {true, HISTOGRAM::grip(hand, level / ::FULL)};
  if (!hold.stands || !(hand.held || hand.lifted)) return STILL;
  level = std::clamp(
    std::round((HISTOGRAM::along(hand) - hold.beside) * ::FULL), ::LEAST,
    ::FULL);
  hold.stands = !hand.lifted;
  return hand.lifted ? SET : PULLED;
}

void laid(
  GFX::Pass &pass, const GFX::Viewport &place, const Standing &standing) {
  const STRING::Hot page = VALUES::GET::laying();
  const COUNTED::Answer answer = COUNTED::input(FACE::GET::page(page));
  const Float level = standing.values[::LEVEL];
  HISTOGRAM::lay(
    pass, place,
    {.channel = ::LIGHT,
     .ink = ::INK,
     .lit = {Whole(level), 256},
     .handles = {0, level / ::FULL, 0},
     .from = 1,
     .count = 1},
    CHART::stamp(answer.turn, 0, standing.values), answer);
}

const Flag filed =
  VALUES::offer(Board{.name = ::BOARD, .turn = ::turned, .lay = ::laid});

}  // namespace
