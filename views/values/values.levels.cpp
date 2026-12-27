// SPDX-License-Identifier: AGPL-3.0-or-later
#include "values.histogram.hpp"
#include "values.pipettes.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::VALUES;
using RECIPE::CHART::Tones;

constexpr STRING::Hot NAME = "levels", BOARD = "levels.histogram";
constexpr STRING::Hot INKS[] = {
  "chart.tone", "chart.red", "chart.green", "chart.blue"};
constexpr Whole LIGHT = 3;

struct Hold {
  Whole handle = NONE;
  Float beside = 0;
  Whole channel = 0;
};
Map<String, Hold> holds;

auto sheet() -> const SHEET::Sheet & { return RECIPE::row(::NAME)->sheet; }

auto number(SHEET::Values &values, STRING::Hot field, Whole page) -> Float & {
  const Whole at = SHEET::find(::sheet(), field);
  return values[SHEET::place(::sheet(), at, page, values)];
}

auto tones(SHEET::Values values, Whole page) -> Tones {
  return {
    ::number(values, "black", page), ::number(values, "middle", page),
    ::number(values, "white", page)};
}

void put(SHEET::Values &values, Whole page, const Tones &tones) {
  ::number(values, "black", page) = tones.black;
  ::number(values, "middle", page) = tones.middle;
  ::number(values, "white", page) = tones.white;
}

auto turned(STRING::Hot page, STRING::Hot id, Standing &standing) -> Told {
  Hold &hold = ::holds[page];
  hold.channel = standing.page;
  CHART::Hand hand = CHART::hand(page, id);
  const Told picked = PIPETTES::turn(page, hand, standing);
  hand.deep -= PIPETTES::ROW;
  if (hand.y >= hand.deep) hand.pressed = false;
  const Float along = HISTOGRAM::along(hand);
  const Tones now = ::tones(standing.values, standing.page);
  if (hand.pressed) {
    hold.handle = RECIPE::CHART::nearest(now, along);
    hold.beside =
      HISTOGRAM::grip(hand, RECIPE::CHART::places(now)[hold.handle]);
  }
  if (hold.handle == NONE || !(hand.held || hand.lifted)) return picked;
  ::put(
    standing.values, standing.page,
    RECIPE::CHART::pulled(now, hold.handle, along - hold.beside));
  if (!hand.lifted) return PULLED;
  hold.handle = NONE;
  return SET;
}

void laid(
  GFX::Pass &pass, const GFX::Viewport &place, const Standing &standing) {
  const STRING::Hot page = VALUES::GET::laying();
  const Whole channel = ::holds[page].channel;
  const COUNTED::Answer answer = COUNTED::input(FACE::GET::page(page));
  const Tones now = ::tones(standing.values, channel);
  const SAMPLE::Pipette held = PIPETTES::held(page);
  HISTOGRAM::lay(
    pass, place,
    {.channel = channel == 0 ? ::LIGHT : channel - 1,
     .ink = ::INKS[channel],
     .lit = {Whole(now.black), Whole(now.white) + 1},
     .handles = RECIPE::CHART::places(now),
     .foot = PIPETTES::ROW},
    CHART::stamp(answer.turn * 4 + held, channel, standing.values), answer,
    [held](RECIPE::CHART::Image &image, Float unit) {
      PIPETTES::draw(image, unit, held);
    });
}

const Flag filed =
  VALUES::offer(Board{.name = ::BOARD, .turn = ::turned, .lay = ::laid});

}  // namespace
