// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>
#include <numbers>

#include "../../text.hpp"
#include "shape.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using SHAPE::act;

constexpr STRING::Hot SIZE = "canvas.size", LEAN = "canvas.lean";
constexpr Whole AFTER = 955;
constexpr double HALF = 180;

void turned() {
  const SHAPE::Act &now = act();
  if (now.document == 0 || !now.shown) return;
  const auto &[x, y, w, h] = now.box;
  Vector<String> parts = {
    std::to_string(std::llround(std::abs(w))),
    std::to_string(std::llround(std::abs(h)))};
  const Flag line = std::string_view(now.tool) == SHAPE::LINE;
  if (line)
    parts.push_back(
      std::to_string(
        std::llround(std::atan2(-h, w) * ::HALF / std::numbers::pi)));
  FOOT::say(FOOT::PULL, PHOTO::TEXT::fill(line ? ::LEAN : ::SIZE, parts));
}

const Flag filed = VIEWS::offer(
  Turn{.name = "shape.told", .stage = TURN, .rank = ::AFTER, .turn = ::turned});

}  // namespace

void PHOTO::VIEWS::SHAPE::guide(const Act &act, const PICTURE::Rule &rule) {
  const RECIPE::VECTOR::Look look = RECIPE::VECTOR::look(*rule);
  if (look.fill.alpha != 0 || (look.ink.alpha != 0 && look.wide > 0)) return;
  Vector<WIRE::Piece> pieces;
  WIRE::line(
    pieces, PATH::flat(RECIPE::VECTOR::path(*rule)),
    VIEWPORTS::GET::standing(act.region).scale);
  WIRE::show(act.document, "shape", std::move(pieces));
}
