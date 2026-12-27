// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.outline.tip.hpp"

#include <algorithm>
#include <cmath>
#include <string_view>

#include "../cartridge.hpp"
#include "split/split.hpp"
#include "views.press.hpp"
#include "views.sizing.hpp"
#include "views.stroke.hpp"
#include "views.viewports.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using OUTLINE::TIP::Ring;
using VIEWPORT::Point;
using Asked = auto (*)(Whole document) -> Flag;

constexpr Float CENT = 100.0f;
constexpr Whole FINE = 3;

auto veils() -> Vector<Asked> & {
  static Vector<Asked> rows;
  return rows;
}

auto pointed(Whole region) -> Flag {
  const PRESS::GET::Hover hover = PRESS::GET::hovered();
  const Whole rank = PRESS::GET::rank();
  const Flag own =
    std::string_view(PRESS::GET::taker()) == ROSTER::GET::options().name;
  return hover.over && hover.region == region &&
         (rank == NONE || rank == PRESS::TOOL || own) &&
         !OUTLINE::TIP::GET::veiled(hover.document);
}

auto shown(Whole region, Point at) -> Point {
  const GFX::Viewport body = SPLIT::GET::body(region);
  const Float scale = VIEWPORTS::GET::standing(region).scale;
  const Point from = VIEWPORTS::GET::window(region).from;
  return {
    std::round(body.x - from.x * scale) + at.x * scale,
    std::round(body.y - from.y * scale) + at.y * scale};
}

auto squared(Whole region, Point at, Whole size) -> Ring {
  const PICTURE::Cell cell = TOOLS::BRUSH::seat(at, size);
  const Float half = Float(size) / 2.0f;
  return {
    .at = ::shown(region, {Float(cell.x) + half, Float(cell.y) + half}),
    .radius = half * VIEWPORTS::GET::standing(region).scale,
    .hard = true,
    .square = true};
}

auto rounded(Whole region, Point at, const TOOLS::STROKE::Tip &tip) -> Ring {
  if (tip.hard && tip.size < Float(::FINE))
    return ::squared(region, at, Whole(tip.size));
  return {
    .at = ::shown(region, at),
    .radius = tip.size / 2.0f * VIEWPORTS::GET::standing(region).scale,
    .roundness = tip.roundness / ::CENT,
    .angle = tip.angle,
    .hardness = tip.hardness / ::CENT,
    .hard = tip.hard};
}

}  // namespace

auto PHOTO::VIEWS::OUTLINE::TIP::veil(Asked asked) -> Flag {
  ::veils().push_back(asked);
  return true;
}

auto PHOTO::VIEWS::OUTLINE::TIP::GET::veiled(Whole document) -> Flag {
  return std::ranges::any_of(
    ::veils(), [document](Asked asked) { return asked(document); });
}

auto PHOTO::VIEWS::OUTLINE::TIP::GET::drawn(Whole region)
  -> std::optional<Ring> {
  const auto &[pulled, where, rest] = SIZING::GET::rest();
  if (pulled ? where != region : !::pointed(region)) return {};
  const Point at = pulled ? rest : PRESS::GET::hovered().at;
  if (const auto tip = STROKE::GET::tip(); tip.size > 0) {
    Ring ring = ::rounded(region, at, tip);
    ring.film = pulled;
    return ring;
  }
  const auto asked = ROSTER::GET::hand().tip;
  const Whole size = asked == nullptr ? 0 : asked().size;
  if (size == 0) return {};
  return ::squared(region, at, size);
}
