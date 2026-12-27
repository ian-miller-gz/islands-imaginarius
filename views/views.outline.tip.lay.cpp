// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <numbers>

#include "views.face.hpp"
#include "views.outline.tip.hpp"
#include "views.surface.hpp"
#include "views.texture.hpp"
#include "views.wire.lay.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using OUTLINE::TIP::Ring;

constexpr STRING::Hot SHADER = "tip", PAGE = "photo";
constexpr STRING::Hot DARK = "outline.dark", LIGHT = "outline.light";
constexpr GFX::Color RED = {1.0f, 0.1f, 0.1f, 0.5f}, CLEAR = {};
constexpr Whole RANK = 95;
constexpr Float NARROW = 4.0f;
constexpr Float ROUND = 12.0f;
constexpr Float THIN = 0.75f;

struct Block {
  VIEWPORT::Point at, halves, along;
  Float flat = 1.0f, rim = 0.0f;
  Float square = 0.0f, cross = 0.0f, hard = 0.0f, texel = 0.0f;
  GFX::Color film, light, dark;
};

auto inked(STRING::Hot style) -> GFX::Color {
  return GUI::GET::style(FACE::GET::page(::PAGE), style).color;
}

void squared(::Block &block, const Ring &ring) {
  const auto side = [radius = ring.radius](Float at) {
    const Float from = std::round(at - radius), to = std::round(at + radius);
    return VIEWPORT::Point{(from + to) / 2.0f, std::max(to - from, 1.0f) / 2};
  };
  const VIEWPORT::Point x = side(ring.at.x), y = side(ring.at.y);
  block.at = {x.x, y.x};
  block.halves = {x.y, y.y};
}

auto blocked(const Ring &ring) -> ::Block {
  const Float turn = ring.angle * std::numbers::pi_v<Float> / 180.0f;
  const Float thin = std::min(1.0f, ::THIN / ring.radius);
  ::Block block{
    .at = ring.at,
    .halves = {ring.radius, ring.radius},
    .along = {std::cos(turn), std::sin(turn)},
    .flat = 1.0f / std::max(ring.roundness, thin),
    .rim = (1.0f - ring.hardness) * ring.radius,
    .square = ring.square ? 1.0f : 0.0f,
    .cross = ring.radius < ::NARROW ? 1.0f : 0.0f,
    .hard = ring.hard ? 1.0f : 0.0f,
    .film = ring.film ? ::RED : ::CLEAR,
    .light = ::inked(::LIGHT),
    .dark = ::inked(::DARK)};
  if (ring.square) ::squared(block, ring);
  return block;
}

auto cropped(const Ring &ring, const SURFACE::Rectangle &view)
  -> GFX::Viewport {
  const Float reach = ring.radius + ::ROUND;
  const Float x = std::max(ring.at.x - reach, view.x);
  const Float y = std::max(ring.at.y - reach, view.y);
  return {
    x, y, std::min(ring.at.x + reach, view.x + view.w) - x,
    std::min(ring.at.y + reach, view.y + view.h) - y};
}

void laid(Whole region, const SURFACE::Look &look, GFX::Pass &pass) {
  const auto ring = OUTLINE::TIP::GET::drawn(region);
  if (!ring) return;
  TEXTURE::lay(
    {.shader = ::SHADER,
     .texture = WIRE::blank(),
     .crop = ::cropped(*ring, look.crop)},
    GFX::pack(::blocked(*ring)), pass);
}

const Flag filed =
  SURFACE::offer({.name = ::SHADER, .rank = ::RANK, .lay = ::laid});

}  // namespace
