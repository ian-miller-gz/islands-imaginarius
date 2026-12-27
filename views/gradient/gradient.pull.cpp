// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <numbers>
#include <string_view>
#include <utility>

#include <island/input.hpp>

#include "gradient.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using GRADIENT::act;
using PRESS::Pull;
using VIEWPORT::Point;

constexpr Char SPACE = ' ';
constexpr Float EIGHTH = std::numbers::pi_v<Float> / 4.0f;

auto wants(const Pull &pull) -> Flag {
  return std::string_view(ROSTER::GET::hand().name) == GRADIENT::NAME &&
         !pull.alt && act().document == 0;
}

void begun(const Pull &pull) {
  const GRADIENT::Choice &now = GRADIENT::GET::choice();
  act() = {
    .document = pull.document,
    .region = pull.region,
    .from = pull.from,
    .to = pull.from,
    .values =
      {0, 0, Float(now.form), Float(now.reverse), Float(now.dither),
       Float(now.clear)},
    .blend = now.blend,
    .opacity = now.opacity};
  RECIPE::STOPS::put(act().values, 0, RAMP::worn(now.whose, now.own));
}

auto straight(Point from, Point to) -> Point {
  const Float x = to.x - from.x, y = to.y - from.y;
  const Float turn = std::round(std::atan2(y, x) / ::EIGHTH) * ::EIGHTH;
  const Float w = std::cos(turn), h = std::sin(turn), length = x * w + y * h;
  return {from.x + w * length, from.y + h * length};
}

void turned(const Pull &pull) {
  if (pull.opened) ::begun(pull);
  GRADIENT::Act &now = act();
  if (now.document == 0) return;
  const Point last = std::exchange(now.to, pull.to);
  if (INPUT::GET::held(Whole(::SPACE))) {
    now.from.x += now.to.x - last.x;
    now.from.y += now.to.y - last.y;
  }
  const Point to = pull.now.shift ? ::straight(now.from, now.to) : now.to;
  now.ends = {now.from.x, now.from.y, to.x, to.y};
  now.released = pull.closed;
}

auto waits() -> Flag { return act().document != 0 && act().released; }

const Flag filed = PRESS::offer(
                     {.name = GRADIENT::NAME,
                      .rank = PRESS::TOOL,
                      .wants = ::wants,
                      .turn = ::turned,
                      .drop = [] { static_cast<void>(GRADIENT::drop()); }}) &&
                   STEPS::offer(
                     STEPS::Step{
                       .name = GRADIENT::NAME,
                       .rank = STEPS::PULL,
                       .escape = [] { return ::waits() && GRADIENT::drop(); },
                       .stands = ::waits,
                       .ends = true});

}  // namespace

auto PHOTO::VIEWS::GRADIENT::act() -> Act & {
  static Act one;
  return one;
}
