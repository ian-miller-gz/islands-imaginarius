// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../cartridge.hpp"
#include "picture.cover.hpp"
#include "picture.recipe.hpp"

namespace PHOTO::PICTURE {

constexpr Whole LAYERS = 256;

enum Blend {
  NORMAL,
  DISSOLVE,
  DARKEN,
  MULTIPLY,
  BURN,
  LINEARBURN,
  DARKER,
  LIGHTEN,
  SCREEN,
  DODGE,
  ADD,
  LIGHTER,
  OVERLAY,
  SOFT,
  HARD,
  VIVID,
  LINEAR,
  PIN,
  MIX,
  DIFFERENCE,
  EXCLUSION,
  SUBTRACT,
  DIVIDE,
  HUE,
  SATURATION,
  COLOUR,
  LUMINOSITY,
  PASS
};

enum Form { PIXEL, GROUP, ADJUSTMENT, FILL, TYPE, SHAPE };

enum Face { BODY, MASK, QUICK };

struct Facts {
  String name;
  Flag shown = true, locked = false;
  Channel opacity = PALETTE::WHOLE;
  Channel fill = PALETTE::WHOLE;
  Blend blend = NORMAL;
  Whole group = 0;
  Flag clipped =
    false;
  Flag clear = false, paint = false, place = false;
  Flag masked = true;
  Flag linked = true;
  Channel density = PALETTE::WHOLE;
  auto operator==(const Facts &) const -> Flag = default;
};

struct Beyond {
  Cell from;
  Tiles tiles;
  Selection mask;
};

struct Layer {
  Whole number = 0;
  Facts facts;
  Tiles tiles;
  Form form = PIXEL;
  Selection mask;
  Rule rule;
  Vector<Rule> effects;
  std::shared_ptr<const Beyond> beyond;
};

}  // namespace PHOTO::PICTURE
