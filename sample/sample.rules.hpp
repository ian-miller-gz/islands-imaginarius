// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"
#include "../recipe.hpp"
#include "sample.hpp"

namespace PHOTO::SAMPLE {

auto valued(
  STRING::Hot name, SHEET::Values values, STRING::Hot field, Float value)
  -> PICTURE::Rule;

auto curved(PICTURE::Size size, const String &name, Vector<PICTURE::Shade> mask)
  -> PICTURE::Layer;

auto vivid(PICTURE::Size size, const String &name) -> PICTURE::Layer;

auto glowing(
  PICTURE::Size size, const PICTURE::Window &box, const PICTURE::Window &room)
  -> PICTURE::Tiles;

auto titled(
  const PICTURE::Picture &picture, const Names &names, const FONTS::Face &face,
  const WORK::Share &share) -> PICTURE::Picture;

}  // namespace PHOTO::SAMPLE
