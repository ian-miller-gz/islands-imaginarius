// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <island/graphics/text/text.hpp>

#include "rulers.lay.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PICTURE::Guide;

constexpr STRING::Hot PAGE = "photo", STYLE = "guide";
constexpr Whole OVER = 5;
constexpr Float WIDE = 1.0f;

void laid(Whole, const SURFACE::Look &look, GFX::Pass &pass) {
  const Vector<Guide> guides = RULERS::GET::drawn(look.document);
  if (guides.empty() || look.lie != SURFACE::Lie{}) return;
  const auto &[x, y, w, h] = look.crop;
  const Float wide =
    std::max(std::round(::WIDE * GFX::TEXT::GET::scale()), 1.0f);
  Vector<WIRE::Piece> pieces;
  for (const auto &[upright, at] : guides) {
    const Float place =
      std::round((upright ? look.left : look.top) + at * look.scale);
    if (upright)
      pieces.push_back({{place, y}, {place, y + h}, wide, WIRE::DARK});
    else
      pieces.push_back({{x, place}, {x + w, place}, wide, WIRE::DARK});
  }
  const GFX::Color ink =
    GUI::GET::style(FACE::GET::page(::PAGE), ::STYLE).color;
  WIRE::lay(
    pieces, {0.0f, 0.0f, 1.0f, {{x, y}, {x + w, y + h}}}, {ink, ink, ink, ink},
    pass);
}

const Flag filed =
  SURFACE::offer({.name = "guides", .rank = ::OVER, .lay = ::laid});

}  // namespace
