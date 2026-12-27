// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include "../views.snap.hpp"
#include "transform.pull.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Spot;
using TRANSFORM::Box;
using TRANSFORM::pull;
namespace HANDS = TOOLS::HANDLES;

constexpr double NEAR = 1e-6;

auto handle(const Box &box, HANDS::Part part) -> Spot {
  const Spot one = box.corners[part / 2 % 4];
  const Spot other = box.corners[(part + 1) / 2 % 4];
  return {(one.x + other.x) / 2, (one.y + other.y) / 2};
}

auto upright(const Box &box) -> Flag {
  const auto &[northwest, northeast, southeast, southwest] = box.corners;
  return std::abs(northwest.y - northeast.y) < ::NEAR &&
         std::abs(southwest.y - southeast.y) < ::NEAR &&
         std::abs(northwest.x - southwest.x) < ::NEAR &&
         std::abs(northeast.x - southeast.x) < ::NEAR;
}

auto window(const Box &box) -> PICTURE::Window {
  const auto &[x, y] = box.corners[0];
  const auto &[east, south] = box.corners[2];
  const auto whole = [](double at) { return Integer(std::lround(at)); };
  return {
    {whole(std::min(x, east)), whole(std::min(y, south))},
    {whole(std::max(x, east)), whole(std::max(y, south))}};
}

auto besides() -> Vector<Whole> { return POSED::GET::held().layers; }

auto carried(const PRESS::Pull &press, Spot by) -> Spot {
  const SNAP::Ways ways = !press.now.shift                       ? SNAP::BOTH
                          : std::abs(by.x) < std::abs(by.y) ? SNAP::DOWN
                                                            : SNAP::ACROSS;
  const auto [x, y] = SNAP::moved(
    press.region, ::window(pull().from), {Float(by.x), Float(by.y)},
    ::besides(), ways);
  return {std::round(double(x)), std::round(double(y))};
}

auto off(const PRESS::Pull &press, Spot at, SNAP::Ways ways) -> Spot {
  const auto [x, y] =
    SNAP::at(press.region, {Float(at.x), Float(at.y)}, ::besides(), ways);
  return {double(x) - at.x, double(y) - at.y};
}

auto along(const PRESS::Pull &press, Spot at, Spot by) -> Spot {
  const Spot far = ::handle(
    pull().from, HANDS::Part((Whole(pull().part) + 4) % Whole(8)));
  const Spot fixed = press.now.alt ? pull().from.middle : far;
  const Spot start = ::handle(pull().from, pull().part);
  const Spot way{start.x - fixed.x, start.y - fixed.y};
  const Spot off = ::off(press, at, SNAP::BOTH);
  const double x = std::abs(off.x), y = std::abs(off.y);
  const Flag across = y < ::NEAR || (x >= ::NEAR && x <= y);
  const double side = across ? way.x : way.y;
  if (std::max(x, y) < ::NEAR || std::abs(side) < ::NEAR) return by;
  static_cast<void>(::off(press, at, across ? SNAP::ACROSS : SNAP::DOWN));
  const double times = (across ? off.x : off.y) / side;
  return {by.x + way.x * times, by.y + way.y * times};
}

}  // namespace

auto PHOTO::VIEWS::TRANSFORM::caught(const PRESS::Pull &press, Spot by)
  -> Spot {
  const HANDS::Part part = pull().part;
  const Flag scales = act().mode == HANDS::FREE || act().mode == HANDS::SCALE;
  if (!scales || press.now.control || !::upright(pull().from)) return by;
  if (part == HANDS::INSIDE) return ::carried(press, by);
  if (part > HANDS::INSIDE) return by;
  const Spot from{double(press.from.x), double(press.from.y)};
  const Box made = HANDS::pulled(
    pull().from, part, act().mode, from, {from.x + by.x, from.y + by.y},
    {press.now.control, press.now.shift, press.now.alt});
  const Spot at = ::handle(made, part);
  if (SNAP::ways(part) == SNAP::BOTH && !press.now.shift) return ::along(press, at, by);
  const Spot off = ::off(press, at, SNAP::ways(part));
  return {by.x + off.x, by.y + off.y};
}
