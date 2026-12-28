// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <format>

#include "../../text.hpp"
#include "transform.pull.hpp"
#include "transform.sheet.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using TRANSFORM::act;
namespace HANDS = TOOLS::HANDLES;

constexpr STRING::Hot NUMBERS = "transform.numbers", GONE = "move.gone";
constexpr Whole SHOWN = 120;

auto written(double value) -> String {
  const double said = std::round(value * 10) / 10;
  return std::format("{:g}", said == 0 ? 0 : said);
}

auto sided(double percent, Whole side) -> String {
  return std::to_string(std::llround(std::abs(percent) * double(side) / 100));
}

void said() {
  if (act().box.corners == act().start.corners) return;
  if (
    TRANSFORM::pull().part == HANDS::INSIDE && act().pulled &&
    !act().numbered) {
    const auto by = [](double value) {
      return std::format("{:+}", std::llround(value));
    };
    const PICTURE::Spot now = act().box.middle;
    const PICTURE::Spot then = TRANSFORM::pull().from.middle;
    return FOOT::say(
      FOOT::PULL,
      PHOTO::TEXT::fill(::GONE, {by(now.x - then.x), by(now.y - then.y)}));
  }
  const auto told = TRANSFORM::numbers();
  if (!told) return;
  const auto [w, h] = TRANSFORM::taken();
  FOOT::say(
    FOOT::PULL,
    PHOTO::TEXT::fill(
      ::NUMBERS, {::sided(told->w, w), ::sided(told->h, h), ::written(told->w),
                  ::written(told->h), ::written(told->angle)}));
}

void worn() {
  const PRESS::GET::Hover hover = PRESS::GET::hovered();
  if (!hover.over || hover.document != act().document) return;
  HANDLES::wear(
    hover.region,
    act().pulled ? TRANSFORM::pull().part
                 : TRANSFORM::grip(hover.region, hover.at),
    act().box);
}

const Flag filed = VIEWS::offer(
                     Turn{
                       .name = TRANSFORM::NAME,
                       .stage = TURN,
                       .rank = ::SHOWN,
                       .turn = TRANSFORM::turn}) &&
                   OUTLINE::TIP::veil(TRANSFORM::GET::standing);

}  // namespace

void PHOTO::VIEWS::TRANSFORM::show() {
  HANDLES::show(act().document, {.box = act().box, .middle = true});
  dress();
  ::said();
  ::worn();
}
