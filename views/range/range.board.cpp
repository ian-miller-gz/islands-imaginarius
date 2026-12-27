// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <utility>

#include <island/gui/nga.hpp>
#include <island/input.hpp>

#include "range.small.hpp"

namespace {
using namespace PHOTO;
using namespace PHOTO::VIEWS;
using GUI::NGA::Ask;
using PICTURE::Cell;
using RANGE::small;
using RANGE::trial;

struct Plate {
  Whole number = 0;
  PICTURE::Size size;
};
Plate plate;

auto fitted(const SURFACE::Rectangle &room) -> SURFACE::Rectangle {
  const Float wide = Float(small().picture.size.w);
  const Float high = Float(small().picture.size.h);
  const Float scale = std::min(room.w / wide, room.h / high);
  const Float w = wide * scale, h = high * scale;
  return {room.x + (room.w - w) / 2, room.y + (room.h - h) / 2, w, h};
}

void picked(STRING::Hot page, STRING::Hot id) {
  const GUI::Handle document = FACE::GET::page(page);
  const auto [w, h] = GUI::GET::extent(document, id);
  GUI::NGA::set(document, id, GUI::NGA::Bounds{0.0f, w, 0.0f, h});
  const Ask pressed = GUI::NGA::GET::pressed(document, id);
  const Ask held = GUI::NGA::GET::stroked(document, id);
  const Ask &now = held.asked ? held : pressed;
  if (!now.asked) return;
  const SURFACE::Rectangle to = ::fitted({0.0f, 0.0f, w, h});
  const Float scale = Float(small().picture.size.w << small().level) / to.w;
  const Cell cell =
    VIEWPORT::cell({(now.x - to.x) * scale, (now.y - to.y) * scale});
  const INPUT::Chord &chord = INPUT::GET::pointer().chord;
  RANGE::pick(cell, cell, RANGE::way(chord.shift, chord.alt));
}

auto turned(STRING::Hot page, STRING::Hot id, VALUES::Standing &standing)
  -> VALUES::Told {
  if (trial().document == 0 || !RANGE::followed()) return VALUES::STILL;
  ::picked(page, id);
  const SHEET::Sheet &sheet = RANGE::sheet();
  RANGE::LIKE::Rule rule = trial().asked;
  rule.fuzziness = SHEET::told(sheet, standing.values, "fuzziness");
  rule.invert = SHEET::told(sheet, standing.values, "invert") > 0.0f;
  RANGE::reduce(rule);
  return VALUES::STILL;
}

void laid(
  GFX::Pass &pass, const GFX::Viewport &place, const VALUES::Standing &) {
  if (!small().stands || small().number != trial().number) return;
  const PICTURE::Size size = small().picture.size;
  if (::plate.size != size) {
    PLATE::destroy(::plate.number);
    ::plate = {PLATE::create(size), size};
    small().owes = true;
  }
  if (std::exchange(small().owes, false))
    PLATE::write(::plate.number, {0, 0}, size, small().rows);
  const SURFACE::Rectangle to = ::fitted({place.x, place.y, place.w, place.h});
  PLATE::lay(
    ::plate.number,
    {.from = {0, 0, Float(size.w), Float(size.h)},
     .to = to,
     .crop = to,
     .smooth = true},
    pass);
}

const Flag filed =
  VALUES::offer({.name = "range.mask", .turn = ::turned, .lay = ::laid});

}  // namespace
