// SPDX-License-Identifier: AGPL-3.0-or-later
#include <memory>

#include "heal.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using STROKE::Engine;
using STROKE::Press;

constexpr PICTURE::Colour BLACK{.alpha = PHOTO::PALETTE::WHOLE};
constexpr Float VEIL = 40;

auto stamped(const Press &press) -> Engine {
  auto from = SOURCE::from(press, HEAL::sample(), HEAL::aligned());
  if (!from) return {};
  const Whole mode = Whole(OWN::value(HEAL::STAMP, "mode"));
  const Flag behind = mode == OWN::FIELDS::BEHIND;
  const Flag under = behind && press.picture.face == PICTURE::BODY;
  return STROKE::engine(
    press,
    {.source = TOOLS::CLONE::source(std::move(*from), press.picture.size),
     .manner = under ? TOOLS::BEHIND : TOOLS::OVER,
     .blend = behind ? PICTURE::NORMAL : PICTURE::Blend(mode),
     .opacity = STROKE::part(OWN::value(HEAL::STAMP, "opacity"))},
    OWN::value(HEAL::STAMP, "flow"));
}

auto mended(
  const Press &press, STRING::Hot tool, STRING::Hot act,
  const TOOLS::Paint &paint, std::optional<TOOLS::CLONE::From> from) -> Engine {
  const TOOLS::STROKE::Tip tip = STROKE::tip(tool);
  const auto stroke =
    TOOLS::STROKE::begin(press.picture, tip, paint, PHOTO::PALETTE::WHOLE);
  HEAL::mending() = {
    .stroke = stroke,
    .from = std::move(from),
    .sample = HEAL::sample(),
    .size = tip.size,
    .act = act,
    .work = nullptr};
  return STROKE::engine(stroke);
}

auto healed(const Press &press) -> Engine {
  const auto from = SOURCE::from(press, HEAL::sample(), HEAL::aligned());
  if (!from) return {};
  return ::mended(
    press, HEAL::HEALING, "act.heal",
    {.source = TOOLS::CLONE::source(*from, press.picture.size)}, from);
}

auto spotted(const Press &press) -> Engine {
  return ::mended(
    press, HEAL::SPOT, "act.spot",
    {.source = TOOLS::plain(::BLACK), .opacity = STROKE::part(::VEIL)}, {});
}

const Flag filed =
  STROKE::offer(
    {.tool = HEAL::STAMP, .act = "act.stamp", .begin = ::stamped}) &&
  STROKE::offer(
    {.tool = HEAL::HEALING,
     .act = "act.heal",
     .begin = ::healed,
     .made = HEAL::made}) &&
  STROKE::offer(
    {.tool = HEAL::SPOT,
     .act = "act.spot",
     .begin = ::spotted,
     .made = HEAL::made});

}  // namespace
