// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <utility>

#include "tools.liquify.internal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::TOOLS::LIQUIFY;
using VIEWPORT::Point;

constexpr Float APART = 0.125f;
constexpr Float NEAR = 0.5f;
constexpr Float BACK = 3.0f;
constexpr Float FAST = 1.5f;
constexpr Float SLICE = 0.1f;

auto apart(const Tip &tip) -> Float {
  return std::max(tip.size / 2.0f * ::APART, 1.0f);
}

auto freezes(Way way) -> Flag { return way == FREEZE || way == THAW; }

auto between(Point from, Point to, Float part) -> Point {
  return {from.x + (to.x - from.x) * part, from.y + (to.y - from.y) * part};
}

void dragged(Act &act, Point to, Float turn, Whole least,
             const WORK::Share &share) {
  const Point from = act.at;
  const Float far = std::hypot(to.x - from.x, to.y - from.y);
  const Whole dabs =
    std::max(Whole(std::ceil(far / ::apart(act.tip))), least);
  const Float part = 1.0f / Float(dabs);
  const Point by = {(to.x - from.x) * part, (to.y - from.y) * part};
  for (Whole at = 1; at <= dabs; ++at)
    lay(
      act.mesh, act.tip,
      {::between(from, to, Float(at) * part), by, turn * part}, share);
  act.at = to;
}

void frozen(Act &act, Point to, const WORK::Share &share) {
  const Float far = std::hypot(to.x - act.at.x, to.y - act.at.y);
  const Float step = ::apart(act.tip);
  Float at = step - act.carried;
  for (; at <= far; at += step)
    lay(act.mesh, act.tip, {::between(act.at, to, at / far), {}, 0}, share);
  act.carried = far - (at - step);
  act.at = to;
}

}  // namespace

void PHOTO::TOOLS::LIQUIFY::press(
  Act &act, const Tip &tip, Point at, const WORK::Share &share) {
  lift(act);
  act.past.push_back(act.mesh);
  act.pressed = true;
  act.tip = tip;
  act.at = at;
  act.carried = 0;
  if (::freezes(tip.way)) lay(act.mesh, tip, {at, {}, 0}, share);
}

void PHOTO::TOOLS::LIQUIFY::pull(
  Act &act, Point to, Float seconds, const WORK::Share &share) {
  if (!act.pressed) return;
  if (::freezes(act.tip.way)) return ::frozen(act, to, share);
  const Flag moves = act.tip.way == WARP || act.tip.way == PUSH;
  const Float turn =
    moves ? 0.0f : (act.tip.way == RECONSTRUCT ? ::BACK : ::FAST) * seconds;
  const Float far = std::hypot(to.x - act.at.x, to.y - act.at.y);
  if (moves && far < ::NEAR) return;
  ::dragged(act, to, turn, 1 + Whole(turn / ::SLICE), share);
}
