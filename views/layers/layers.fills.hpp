// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "layers.hpp"

namespace PHOTO::VIEWS::LAYERS::FILLS {

constexpr STRING::Hot MENU = "layer.fill";
constexpr STRING::Hot BOTH = "layers.made";

void solid(Whole document);

void mix(Whole document, Whole layer);

void gradient(Whole document);

void begin(Whole document, Whole layer, PHOTO::PALETTE::Colour colour);

auto coloured(
  const PICTURE::Picture &picture, Whole layer, PHOTO::PALETTE::Colour colour)
  -> PICTURE::Picture;

auto seat() -> String;

}  // namespace PHOTO::VIEWS::LAYERS::FILLS
