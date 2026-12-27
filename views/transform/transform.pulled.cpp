// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "transform.pull.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using TRANSFORM::act, TRANSFORM::pull;
namespace HANDS = TOOLS::HANDLES;

auto spot(VIEWPORT::Point at) -> PICTURE::Spot {
  return {double(at.x), double(at.y)};
}

auto reached(const PRESS::Pull &press) -> PICTURE::Spot {
  const PICTURE::Spot from = ::spot(press.from), to = ::spot(press.to);
  if (pull().part >= HANDS::OUTSIDE || act().mode == HANDS::ROTATE) return to;
  const auto [x, y] = TRANSFORM::caught(
    press, {std::round(to.x - from.x), std::round(to.y - from.y)});
  return {from.x + x, from.y + y};
}

}  // namespace

auto PHOTO::VIEWS::TRANSFORM::pulled(const PRESS::Pull &press) -> Box {
  const auto made = [&](HANDS::Mode mode, Flag control) {
    return HANDS::pulled(
      pull().from, pull().part, mode, ::spot(press.from), ::reached(press),
      {control, press.now.shift, press.now.alt});
  };
  const TRANSFORM::Box box = made(act().mode, press.now.control);
  const Flag bent =
    act().even && !HANDS::numbers(box, TRANSFORM::taken()).has_value();
  return bent ? made(HANDS::FREE, false) : box;
}
