// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.vector.hpp"

namespace PHOTO::RECIPE::FIGURE {

constexpr STRING::Hot RECTANGLE = "rectangle", ELLIPSE = "ellipse";
constexpr STRING::Hot LINE = "line", PATH = "path", POLYGON = "polygon";

constexpr Float FAR = 32768;
constexpr Float THICK = 1000;
constexpr Float ROUND = 5000;

auto boxed(const Vector<SHEET::Field> &own = {}) -> Vector<SHEET::Field>;

auto placing(const PICTURE::Recipe &recipe) -> PHOTO::PATH::Turn;

struct Scale {
  double by = 1;
  Flag even = true;
};
auto scale(const PHOTO::PATH::Turn &turn) -> Scale;

auto joined(const PHOTO::PATH::Turn &first, const PHOTO::PATH::Turn &second)
  -> PHOTO::PATH::Turn;

auto turned(const PICTURE::Rule &rule, const PHOTO::PATH::Turn &turn)
  -> PICTURE::Rule;

auto pointed(const PICTURE::Rule &rule, const PHOTO::PATH::Turn &turn)
  -> PICTURE::Rule;

auto pathed(const PICTURE::Rule &rule, const PHOTO::PATH::Path &path)
  -> PICTURE::Rule;

auto freed(const PICTURE::Rule &rule, const PHOTO::PATH::Turn &turn)
  -> PICTURE::Rule;

}  // namespace PHOTO::RECIPE::FIGURE
