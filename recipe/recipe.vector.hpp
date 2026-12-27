// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../path.hpp"
#include "recipe.hpp"

namespace PHOTO::RECIPE::VECTOR {

struct Look {
  PICTURE::Colour fill, ink;
  double wide = 0;
  PATH::Side side = PATH::INSIDE;
  Flag smooth = true;
};

struct Figure {
  SHEET::Sheet sheet;
  auto (*path)(const PICTURE::Recipe &recipe) -> PATH::Path = nullptr;
  auto (*turned)(const PICTURE::Rule &rule, const PATH::Turn &turn)
    -> PICTURE::Rule = nullptr;
};

auto offer(const Figure &figure) -> Flag;

auto figure(const String &name) -> const Figure *;

auto number(const PICTURE::Recipe &recipe, STRING::Hot id) -> Float;

auto colour(const PICTURE::Recipe &recipe, STRING::Hot id) -> PICTURE::Colour;

auto with(
  const PICTURE::Rule &rule, STRING::Hot id, const SHEET::Values &values)
  -> PICTURE::Rule;

auto look(const PICTURE::Recipe &recipe) -> Look;

auto path(const PICTURE::Recipe &recipe) -> PATH::Path;

auto reach(const PICTURE::Recipe &recipe) -> PICTURE::Window;

auto moved(const PICTURE::Rule &rule, Float x, Float y) -> PICTURE::Rule;

auto turned(const PICTURE::Rule &rule, const PATH::Turn &turn) -> PICTURE::Rule;

auto kernel(const PICTURE::Recipe &recipe, const Place &place) -> Kernel;

}  // namespace PHOTO::RECIPE::VECTOR
