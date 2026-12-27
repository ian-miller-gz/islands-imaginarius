// SPDX-License-Identifier: AGPL-3.0-or-later
#include <algorithm>
#include <cmath>

#include <island/graphics/sprites/sprites.hpp>
#include <island/graphics/text/text.hpp>
#include <island/gui/gui.hpp>
#include <logger.hpp>

#include "../icons.hpp"
#include "views.marks.hpp"

namespace {
using namespace PHOTO;
using VIEWS::MARKS::Drawing;
namespace ATLASES = GFX::SPRITES::ATLASES;

constexpr STRING::Hot PREFIX = "mark.", CATEGORY = "~/photo/marks";
constexpr Byte WHITE = Byte(0xff);

Whole bound = 0;

auto side() -> Whole {
  const Float wanted = std::round(ICONS::SIDE * GFX::TEXT::GET::scale());
  return std::max(ICONS::SIDE, Whole(wanted));
}

void bind(const Drawing &drawing) {
  Vector<Byte> pixels;
  for (const Byte ink : ICONS::drawn(drawing.paths, ::bound))
    pixels.insert(pixels.end(), {::WHITE, ::WHITE, ::WHITE, ink});
  const String name = ::PREFIX + String(drawing.name);
  if (pixels.empty())
    return LOGGER::get(::CATEGORY).error("drawing refused " + name);
  const ATLASES::Cell cell = {::bound, ::bound};
  GUI::bind(name.c_str(), ATLASES::create(::bound, ::bound, cell, pixels));
}

}  // namespace

void PHOTO::VIEWS::MARKS::draft() {
  ::bound = ::side();
  for (const Drawing &drawing : GET::drawings()) ::bind(drawing);
}

auto PHOTO::VIEWS::MARKS::scaled() -> Flag {
  if (::side() == ::bound) return false;
  draft();
  return true;
}
