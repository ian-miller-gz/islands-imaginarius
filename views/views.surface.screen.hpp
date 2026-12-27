// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <list>

#include "views.surface.hpp"

namespace PHOTO::VIEWS::SURFACE {

struct State {
  Whole changed = 1, written = 0;
};

struct Held {
  Whole version = 0;
  PICTURE::Tile laid;
};

struct Screen {
  Whole document = 0, level = 0;
  Whole region = NONE;
  PICTURE::Size size;
  GFX::Handle texture = GFX::NONE;
  Vector<State> tiles;
  Map<Whole, Held> held;
  PICTURE::Picture laid;
  COMPOSITE::Flat flat;
  Whole version = 1;
  double changed = 0.0;
  Flag rough = false;
  Whole seen = 0;
};

auto screen(Whole document, Whole level, Whole region, PICTURE::Size size)
  -> Screen &;

auto screens() -> std::list<Screen> &;

void drop(Whole document);

void compare(Screen &screen, const PICTURE::Picture &picture);

auto late(const Screen &screen, const Vector<Whole> &tiles) -> Vector<Whole>;

auto written(const Screen &screen, const Vector<Whole> &tiles) -> Flag;

auto make(Screen &screen, const Vector<Whole> &tiles, Float seconds) -> Flag;

void carry(Screen &screen, const Vector<Whole> &tiles);

auto finish(Screen &screen, const Vector<Whole> &tiles, Float seconds) -> Flag;

auto cost() -> Float;

}  // namespace PHOTO::VIEWS::SURFACE
