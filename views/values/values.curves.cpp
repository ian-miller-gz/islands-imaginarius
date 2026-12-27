// SPDX-License-Identifier: AGPL-3.0-or-later
#include "values.curves.hpp"

#include <algorithm>
#include <utility>

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::VALUES;
using CURVES::Knots, CURVES::Shown;

constexpr STRING::Hot NAME = "curves", GRAPH = "graph", FULL = "curves.full";
constexpr Float MOST = 255;

auto place(const SHEET::Values &values, Whole channel) -> Whole {
  const SHEET::Sheet &sheet = RECIPE::row(::NAME)->sheet;
  return SHEET::place(sheet, SHEET::find(sheet, ::GRAPH), channel, values);
}

void renewed(Shown &shown, const Knots &now, Whole channel) {
  const Flag other = channel != shown.channel;
  if (other || (!shown.hold.stands && now != shown.line)) shown.hold = {};
  shown.channel = channel;
}

auto struck(Shown &shown, Knots &now) -> Told {
  if (std::exchange(shown.back, false))
    return shown.hold = {}, now = shown.first, SET;
  const Knots before = now;
  const Float in = std::exchange(shown.in, 0),
              out = std::exchange(shown.out, 0);
  const Flag thrown = std::exchange(shown.thrown, false);
  const Whole knot = shown.hold.knot;
  if (knot >= now.size() || shown.hold.stands) return STILL;
  if (in != 0 || out != 0)
    now =
      RECIPE::CURVE::moved(now, knot, {now[knot].in + in, now[knot].out + out});
  if (thrown) now = CURVES::thrown(shown.hold, now);
  return now == before ? STILL : SET;
}

auto drawn(const CURVES::Stroke &stroke, Shown &shown, Knots &now) -> Told {
  CURVES::Hold &hold = shown.hold;
  if (!stroke.pressed && !stroke.held && !stroke.lifted)
    return hold.stands = false, STILL;
  now = CURVES::drawn(hold, now, stroke);
  if (hold.full) FOOT::note(FOOT::TOLD, ::FULL);
  if (!hold.turned) return STILL;
  if (!stroke.lifted) return PULLED;
  hold.turned = false;
  return SET;
}

auto turned(STRING::Hot page, STRING::Hot id, Standing &standing) -> Told {
  Shown &shown = CURVES::shown(page);
  Knots now = CURVES::line(standing.values, standing.page);
  ::renewed(shown, now, standing.page);
  const auto picked = CURVES::picked(page, shown, now);
  Told told =
    ::drawn(picked.value_or(CURVES::stroke(CHART::hand(page, id))), shown, now);
  told = std::max(told, ::struck(shown, now));
  told = std::max(told, CURVES::typed(page, shown, now));
  shown.line = now;
  if (told != STILL)
    RECIPE::CURVE::put(
      standing.values, ::place(standing.values, standing.page), now);
  return told;
}

const Flag filed = VALUES::offer(
  Board{.name = CURVES::BOARD, .turn = ::turned, .lay = CURVES::lay});

}  // namespace

auto PHOTO::VIEWS::VALUES::CURVES::shown(STRING::Hot page) -> Shown & {
  static Map<String, Shown> all;
  return all[page];
}

auto PHOTO::VIEWS::VALUES::CURVES::line(
  const SHEET::Values &values, Whole channel) -> Knots {
  return RECIPE::CURVE::knots(values, ::place(values, channel));
}

auto PHOTO::VIEWS::VALUES::CURVES::stroke(const CHART::Hand &hand) -> Stroke {
  const Float wide = std::max(hand.wide - AIR * 2, 1.0f);
  const Float deep = std::max(hand.deep - AIR * 2, 1.0f);
  return {
    .at =
      {(hand.x - AIR) / wide * ::MOST, (1 - (hand.y - AIR) / deep) * ::MOST},
    .reach = NEAR / wide * ::MOST,
    .room = (ROOM + AIR) / wide * ::MOST,
    .pressed = hand.pressed,
    .held = hand.held,
    .lifted = hand.lifted};
}
