// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>
#include <utility>

#include "brush.window.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using PHOTO::PALETTE::Colour;
using TOOLS::STROKE::Tip;

constexpr Whole BYTES = 4;
constexpr Float LONGEST = 22.0f, TOP = 1.0f;

struct Drawn {
  Whole plate = 0;
  PICTURE::Size size;
  Vector<Float> made;
};
Drawn tips, sample;

auto unit() -> Float { return ROOM::placed({0.0f, 0.0f, 1.0f, 1.0f}).w; }

auto ink() -> Colour {
  const GFX::Color ink = GUI::GET::style(RAISED::GET::page(), "ink").color;
  const auto part = [](Float one) {
    return PHOTO::PALETTE::Channel(std::llround(one * 255.0f));
  };
  return {part(ink.r), part(ink.g), part(ink.b), PHOTO::PALETTE::WHOLE};
}

void laid(
  GFX::Pass &pass, const GFX::Viewport &place, Drawn &drawn, const Tip &tip,
  void (*draw)(Vector<Byte> &, PICTURE::Size, const Tip &)) {
  const PICTURE::Size size = {
    Whole(std::max(std::round(place.w), 1.0f)),
    Whole(std::max(std::round(place.h), 1.0f))};
  const Vector<Float> made = {
    tip.size,
    tip.hardness,
    tip.spacing,
    tip.angle,
    tip.roundness,
    Float(tip.hard),
    Float(FACE::GET::turns()),
    Float(ink().red)};
  if (size != drawn.size) {
    PLATE::destroy(drawn.plate);
    drawn = {.plate = PLATE::create(size), .size = size};
  }
  if (std::exchange(drawn.made, made) != made) {
    Vector<Byte> rows(size.w * size.h * ::BYTES);
    draw(rows, size, tip);
    PLATE::write(drawn.plate, {0, 0}, size, rows);
  }
  const Float w = Float(size.w), h = Float(size.h);
  const SURFACE::Rectangle to = {
    std::round(place.x), std::round(place.y), w, h};
  PLATE::lay(drawn.plate, {.from = {0, 0, w, h}, .to = to, .crop = to}, pass);
}

void stroked(Vector<Byte> &rows, PICTURE::Size size, const Tip &tip) {
  Tip held = tip;
  held.size = std::min(tip.size, ::LONGEST) * ::unit();
  BRUSH::inked(rows, size.w, 0, 0, BRUSH::sampled(size, held), ::ink());
}

void readied(Vector<Byte> &rows, PICTURE::Size size, const Tip &tip) {
  const Whole side = Whole(BRUSH::MARK * ::unit());
  for (Whole each = 0; each < BRUSH::ready().size(); ++each) {
    Tip one = BRUSH::ready()[each].tip;
    one.size = std::min(one.size, BRUSH::MARK) * ::unit();
    one.hard = tip.hard;
    const Float x = Float(each % BRUSH::ACROSS) * BRUSH::CELL +
                    (BRUSH::CELL - BRUSH::MARK) / 2.0f;
    const Float y = Float(each / BRUSH::ACROSS) * BRUSH::ROW + ::TOP;
    const Whole west = Whole(x * ::unit()), north = Whole(y * ::unit());
    if (west + side > size.w || north + side > size.h) continue;
    BRUSH::inked(
      rows, size.w, west, north, BRUSH::dabbed({side, side}, one), ::ink());
  }
}

void sampled(
  GFX::Pass &pass, const GFX::Viewport &place, const VALUES::Standing &) {
  ::laid(pass, place, ::sample, STROKE::GET::tip(), ::stroked);
}

void listed(
  GFX::Pass &pass, const GFX::Viewport &place, const VALUES::Standing &) {
  ::laid(pass, place, ::tips, {.hard = STROKE::GET::tip().hard}, ::readied);
}

const Flag filed = VALUES::offer({.name = "nib.sample", .lay = ::sampled}) &&
                   VALUES::offer({.name = "nib.tips", .lay = ::listed});

}  // namespace
