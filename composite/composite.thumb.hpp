// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"

namespace PHOTO::COMPOSITE::THUMB {

auto fit(PICTURE::Size size, Whole side) -> PICTURE::Size;

struct Part {
  Whole x = 0, y = 0, w = 0, h = 0;
  auto operator==(const Part &) const -> Flag = default;
};

auto part(PICTURE::Size size, Whole side, Whole tile) -> Part;

auto covered(PICTURE::Size size, PICTURE::Size fit, const Part &part)
  -> PICTURE::Window;

auto read(PICTURE::Size size, Whole side, const Part &part) -> Vector<Whole>;

auto mean(const PICTURE::Tiles &tiles, const PICTURE::Window &window)
  -> PICTURE::Colour;

void lay(
  const PICTURE::Layer &layer, PICTURE::Size size, const Part &part,
  Vector<Byte> &cell, Whole side);

void lay(
  const PICTURE::Cover &cover, const Part &part, Vector<Byte> &cell,
  Whole side);

auto seen(PICTURE::Size size, const PICTURE::Window &drawn, Whole side)
  -> PICTURE::Window;

void lay(
  const PICTURE::Layer &layer, const PICTURE::Window &seen, PICTURE::Size fit,
  Vector<Byte> &cell, Whole side);

}  // namespace PHOTO::COMPOSITE::THUMB
