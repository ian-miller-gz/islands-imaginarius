// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <format>

#include "../../text.hpp"
#include "crop.pull.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using VIEWS::CROP::act;
using VIEWS::CROP::Crop;
namespace CROPS = TOOLS::CROP;
namespace HANDS = TOOLS::HANDLES;

constexpr STRING::Hot SIZE = "crop.size", TURNED = "crop.size.turned";
constexpr STRING::Hot LEVEL = "crop.level";

void said() {
  const Crop &crop = act().now.crop;
  const auto degrees = [](double angle) {
    return std::format("{:.1f}", angle);
  };
  if (act().ruled) {
    const double angle = CROPS::straightened(act().from, act().to);
    return FOOT::say(FOOT::PULL, PHOTO::TEXT::fill(::LEVEL, {degrees(angle)}));
  }
  Vector<String> parts = {
    std::to_string(std::llround(crop.w)), std::to_string(std::llround(crop.h))};
  if (crop.angle != 0) parts.push_back(degrees(crop.angle));
  FOOT::say(
    FOOT::PULL, PHOTO::TEXT::fill(crop.angle == 0 ? ::SIZE : ::TURNED, parts));
}

void worn() {
  const PRESS::GET::Hover hover = PRESS::GET::hovered();
  if (!hover.over || hover.document != act().document) return;
  if (*PRESS::GET::taker() != '\0' && !act().pulled) return;
  const HANDS::Part part = act().pulled
                             ? VIEWS::CROP::pull().part
                             : VIEWS::CROP::grip(hover.region, hover.at);
  const Flag draws =
    act().pulled ? VIEWS::CROP::pull().draws : VIEWS::CROP::draws();
  if (act().ruled || (part == HANDS::INSIDE && draws)) return;
  HANDLES::wear(hover.region, part, CROPS::box(VIEWS::CROP::seen(act().now)));
}

}  // namespace

auto PHOTO::VIEWS::CROP::draws() -> Flag { return !GET::cuts(); }

auto PHOTO::VIEWS::CROP::grip(Whole region, VIEWPORT::Point at)
  -> TOOLS::HANDLES::Part {
  const HANDS::Part part =
    HANDS::grip(CROPS::box(seen(act().now)), spot(at), HANDLES::unit(region));
  return part == HANDS::MIDDLE ? HANDS::INSIDE : part;
}

void PHOTO::VIEWS::CROP::show() {
  if (!free()) return;
  constexpr HANDLES::Lines LINES[] = {
    HANDLES::THIRDS, HANDLES::GRID, HANDLES::PLAIN};
  const Flag cuts = GET::cuts();
  HANDLES::show(
    act().document,
    {.box = CROPS::box(seen(act().now)),
     .knobs = !FRAMING::GET::working(),
     .veil = cuts,
     .lines = cuts && !act().ruled ? LINES[choice().lines] : HANDLES::PLAIN,
     .ruled = act().ruled,
     .from = act().from,
     .to = act().to});
  if (cuts || act().pulled) ::said();
  ::worn();
}
