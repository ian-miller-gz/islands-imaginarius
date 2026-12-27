// SPDX-License-Identifier: AGPL-3.0-or-later
#include "views.wire.lay.hpp"

#include <utility>

#include "views.face.hpp"
#include "views.texture.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using WIRE::View;

constexpr STRING::Hot SHADER = "wire", PAGE = "photo", ACCENT = "accent";
constexpr STRING::Hot DARK = "ants.dark", LIGHT = "ants.light", DIM = "dim";
constexpr Float WASHED = 1.0f / 3.0f;

struct Inks {
  GFX::Color dark, light, accent, wash;
};

struct Block {
  WIRE::Lines lines;
  Inks inks;
  GFX::Color dim;
  std::array<WIRE::Row, 2> quad{};
  Float count = 0.0f, veiled = 0.0f, texel = 0.0f, spare = 0.0f;
};

auto inked() -> const ::Block & {
  static ::Block block;
  static Whole read = PHOTO::NONE;
  const Whole turns = FACE::GET::turns();
  if (std::exchange(read, turns) == turns) return block;
  const GUI::Handle page = FACE::GET::page(::PAGE);
  const auto ink = [page](STRING::Hot style) {
    return GUI::GET::style(page, style).color;
  };
  block.inks = {ink(::DARK), ink(::LIGHT), ink(::ACCENT), ink(::ACCENT)};
  block.inks.wash.a *= ::WASHED;
  block.dim = ink(::DIM);
  return block;
}

void drawn(const ::Block &block, const VIEWPORT::Window &box, GFX::Pass &pass) {
  const auto &[from, to] = box;
  TEXTURE::lay(
    {.shader = ::SHADER,
     .texture = WIRE::blank(),
     .crop = {from.x, from.y, to.x - from.x, to.y - from.y}},
    GFX::pack(block), pass);
}

void veiled(const WIRE::Corners &corners, const View &view, GFX::Pass &pass) {
  ::Block block = ::inked();
  for (Whole one = 0; one < corners.size(); ++one) {
    WIRE::Row &row = block.quad[one / 2];
    row[one % 2 * 2] = view.left + corners[one].x * view.scale;
    row[one % 2 * 2 + 1] = view.top + corners[one].y * view.scale;
  }
  block.veiled = 1.0f;
  ::drawn(block, view.crop, pass);
}

}  // namespace

void PHOTO::VIEWS::WIRE::lay(
  const Vector<Piece> &pieces, const View &view, const Colours &inks,
  GFX::Pass &pass) {
  ::Block block = ::inked();
  block.inks = {inks[DARK], inks[LIGHT], inks[ACCENT], inks[WASH]};
  for (const WIRE::Block &lines : blocks(pieces, view)) {
    block.lines = lines.lines;
    block.count = Float(lines.count);
    ::drawn(block, lines.box, pass);
  }
}

void PHOTO::VIEWS::WIRE::lay(
  Whole, const SURFACE::Look &look, GFX::Pass &pass) {
  const auto &[x, y, w, h] = look.crop;
  const View view{look.left, look.top, look.scale, {{x, y}, {x + w, y + h}}};
  for (const auto &[whose, one] : standing()) {
    if (one.document != look.document) continue;
    if (one.veil) ::veiled(*one.veil, view, pass);
    for (const WIRE::Block &lines : blocks(one.pieces, view)) {
      ::Block block = ::inked();
      block.lines = lines.lines;
      block.count = Float(lines.count);
      ::drawn(block, lines.box, pass);
    }
  }
}
