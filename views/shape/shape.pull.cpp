// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <utility>

#include <island/input.hpp>

#include "../../session.hpp"
#include "../views.snap.hpp"
#include "shape.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PRESS::Pull;
using SHAPE::act;

constexpr Char SPACE = ' ';
constexpr double LEAST = 3;

auto wants(const Pull &pull) -> Flag {
  return *SHAPE::hand() != '\0' && !pull.control && act().document == 0;
}

auto placed(VIEWPORT::Point at) -> PATH::Point {
  return {double(at.x), double(at.y)};
}

void begun(const Pull &pull) {
  act() = {
    .document = pull.document,
    .region = pull.region,
    .tool = SHAPE::hand(),
    .rule = SHAPE::rule(),
    .centred = SHAPE::told("centred") > 0,
    .pixels = SHAPE::told("mode") > 0,
    .from = ::placed(SNAP::at(pull.region, pull.from))};
  act().to = act().from;
}

void turned(const Pull &pull) {
  if (pull.opened) ::begun(pull);
  SHAPE::Act &now = act();
  if (now.document == 0) return;
  now.manner = {pull.now.shift, pull.now.alt != now.centred};
  const Flag carries = INPUT::GET::held(Whole(::SPACE));
  const PATH::Point last = std::exchange(
    now.to, ::placed(carries ? pull.to : SNAP::at(pull.region, pull.to)));
  if (carries) {
    now.from.x += std::round(now.to.x) - std::round(last.x);
    now.from.y += std::round(now.to.y) - std::round(last.y);
  }
  now.released = pull.closed;
}

auto waits() -> Flag { return act().document != 0 && act().released; }

const Flag filed = PRESS::offer(
                     {.name = "shape",
                      .rank = PRESS::TOOL,
                      .wants = ::wants,
                      .turn = ::turned,
                      .drop = [] { static_cast<void>(SHAPE::drop()); }}) &&
                   STEPS::offer(
                     STEPS::Step{
                       .name = "shape",
                       .rank = STEPS::PULL,
                       .escape = [] { return ::waits() && SHAPE::drop(); },
                       .stands = ::waits,
                       .ends = true});

}  // namespace

auto PHOTO::VIEWS::SHAPE::act() -> Act & {
  static Act one;
  return one;
}

auto PHOTO::VIEWS::SHAPE::drop() -> Flag {
  const Act last = std::exchange(act(), {});
  if (last.shown) VECTOR::drop();
  WIRE::hide("shape");
  return last.document != 0;
}

auto PHOTO::VIEWS::SHAPE::pulled(const Act &act) -> Flag {
  const double scale = double(VIEWPORTS::GET::standing(act.region).scale);
  const double way =
    std::hypot(act.to.x - act.from.x, act.to.y - act.from.y) * scale;
  const TOOLS::FIGURE::Box box = SHAPE::box(act);
  return way >= ::LEAST && (box.w != 0 || box.h != 0);
}

auto PHOTO::VIEWS::SHAPE::box(const Act &act) -> TOOLS::FIGURE::Box {
  if (std::string_view(act.tool) != LINE)
    return TOOLS::FIGURE::boxed(act.from, act.to, act.manner);
  const Float thick = RECIPE::VECTOR::number(*act.rule, "thickness");
  return TOOLS::FIGURE::lined(act.from, act.to, act.manner, double(thick));
}
