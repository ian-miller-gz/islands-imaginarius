// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <format>
#include <numbers>
#include <utility>

#include "../../text.hpp"
#include "gradient.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using GRADIENT::Ends;

constexpr STRING::Hot READING = "gradient.pulled";
constexpr Whole SEATED = 955;
constexpr Float HALF = 180.0f;

Flag shows = false;

auto pieces(const Ends &ends) -> Vector<WIRE::Piece> {
  const auto &[ax, ay, bx, by] = ends;
  Vector<WIRE::Piece> made;
  WIRE::line(made, {{{{ax, ay}, {bx, by}}, false}}, 0.0f);
  WIRE::handle(made, {ax, ay}, false);
  WIRE::handle(made, {bx, by}, true);
  return made;
}

auto reading(const Ends &ends) -> String {
  const Float w = ends.bx - ends.ax, h = ends.by - ends.ay;
  const Float turn = std::atan2(-h, w) * ::HALF / std::numbers::pi_v<Float>;
  const auto side = [](Float one) {
    return std::format("{:.0f}", std::fabs(one));
  };
  return PHOTO::TEXT::fill(
    ::READING, {side(w), side(h), std::format("{:.1f}", turn + 0.0f)});
}

void turned() {
  const GRADIENT::Act &now = GRADIENT::act();
  const Flag stands = now.document != 0 && !now.released;
  if (std::exchange(::shows, stands) && !stands) WIRE::hide(GRADIENT::NAME);
  if (!stands) return;
  WIRE::show(now.document, GRADIENT::NAME, ::pieces(now.ends));
  FOOT::say(FOOT::PULL, ::reading(now.ends));
}

const Flag filed = VIEWS::offer(
  Turn{
    .name = "gradient.guide",
    .stage = TURN,
    .rank = ::SEATED,
    .turn = ::turned});

}  // namespace
