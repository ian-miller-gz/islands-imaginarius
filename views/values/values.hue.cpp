// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <string_view>

#include "../views.picked.hpp"
#include "values.chart.hpp"
#include "values.pick.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using namespace PHOTO::VIEWS::VALUES;
namespace DRAWN = PHOTO::RECIPE::CHART;

constexpr STRING::Hot NAME = "hue", BOARD = "hue.bars", LINE = "hue.line";
constexpr STRING::Hot INK = "ink";
constexpr Float STRIP = 12.0f, ROUND = 360.0f, SIXTH = 60.0f;
constexpr Float WHOLE = 15.0f, REACH = 45.0f;

Map<String, Whole> ranges;

auto turned(STRING::Hot page, STRING::Hot, Standing &standing) -> Told {
  ::ranges[page] = standing.page;
  if (std::string_view(page) != FORM::NAME) return STILL;
  PICKED::ask(page, ::LINE);
  const auto pick = PICKED::take(page);
  if (pick && !pick->dropped) standing.page = SAMPLE::range(pick->colour);
  return STILL;
}

void bar(
  DRAWN::Image &image, const Vector<PICTURE::Colour> &colours, Float y,
  Float deep) {
  for (Whole x = 0; x < colours.size(); ++x)
    DRAWN::filled(image, {Float(x), y, 1.0f, deep}, colours[x]);
}

void marked(
  DRAWN::Image &image, Float middle, Float half, Float y, Float deep) {
  const Float unit = Float(image.size.w) / ::ROUND;
  for (const Float around : {middle - ::ROUND, middle, middle + ::ROUND}) {
    const Float from = std::clamp(around - half, 0.0f, ::ROUND);
    const Float to = std::clamp(around + half, 0.0f, ::ROUND);
    if (to > from)
      DRAWN::filled(
        image, {from * unit, y, (to - from) * unit, deep}, CHART::ink(::INK));
  }
}

void painted(
  DRAWN::Image &image, Float unit, const SHEET::Values &values, Whole range) {
  const auto bars =
    RECIPE::HUE::bars(*RECIPE::made(::NAME, values), image.size.w);
  const Float deep = std::round(::STRIP * unit), high = Float(image.size.h);
  ::bar(image, bars.before, 0.0f, deep);
  ::bar(image, bars.after, high - deep, deep);
  if (range == 0) return;
  const Float room = high - deep * 2.0f, middle = Float(range - 1) * ::SIXTH;
  const Float thin = std::max(1.0f, std::round(room / 4.0f));
  ::marked(image, middle, ::REACH, deep + std::floor((room - thin) / 2), thin);
  ::marked(image, middle, ::WHOLE, deep, room);
}

void laid(
  GFX::Pass &pass, const GFX::Viewport &place, const Standing &standing) {
  const Whole range = ::ranges[VALUES::GET::laying()];
  CHART::lay(
    pass, place, ::NAME, CHART::stamp(0, range, standing.values),
    [&](DRAWN::Image &image, Float unit) {
      ::painted(image, unit, standing.values, range);
    });
}

const Flag filed =
  VALUES::offer(Board{.name = ::BOARD, .turn = ::turned, .lay = ::laid});

}  // namespace
