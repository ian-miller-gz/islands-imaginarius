// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.surface.screen.hpp"

namespace PHOTO::VIEWS::SURFACE {

auto moment() -> double;

struct Purse {
  Purse();
  Purse(const Purse &) = delete;
  auto operator=(const Purse &) -> Purse & = delete;
  ~Purse();
  double since = 0.0;
};

auto left() -> Float;

struct Follow {
  COMPOSITE::Levels levels;
  Whole whole = 0;
  Whole late = 0;
};

auto follow(Whole document, Whole level) -> const Follow &;

auto apart(Whole document, Whole region) -> const PICTURE::Picture *;

auto level(Float scale) -> Whole;

auto viewed(const Look &look, PICTURE::Size size, Whole level, Integer more = 0)
  -> Vector<Whole>;

auto old(Whole region, const Look &look, Whole level) -> const Screen *;

auto tried(Whole region, const Look &look, const PICTURE::Picture &trial)
  -> const Screen *;

auto sourced(Whole region, const Look &look) -> const Screen *;

void ahead(const Look &look, const Follow &follow);

void note(Whole region, Whole document, Whole tiles);

void draw(
  const Screen &screen, PICTURE::Size size, const Look &look, GFX::Pass &pass);

void count(Whole laid, Whole carried);

}  // namespace PHOTO::VIEWS::SURFACE
