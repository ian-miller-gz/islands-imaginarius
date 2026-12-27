// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "recipe.edge.hpp"

namespace PHOTO::RECIPE::STYLE {

enum Side { BENEATH, WITHIN };

struct Asked {
  const PICTURE::Recipe &recipe;
  const EDGE::Shape &shape;
  PICTURE::Window window;
  Whole level = 0;
  Side side = BENEATH;
};

struct Row {
  STRING::Hot name = "";
  Whole rank = 0;
  Flag beneath = false, within = false;
  auto (*reach)(const PICTURE::Recipe &recipe, Whole level) -> Whole = nullptr;
  auto (*cover)(const Asked &asked) -> EDGE::Plane = nullptr;
};

auto offer(const Row &row) -> Flag;

auto rows() -> const Vector<Row> &;

auto row(const String &name) -> const Row *;

auto sheet(
  STRING::Hot name, STRING::Hot title, PICTURE::Blend mode, Float opacity,
  Float colour, const Vector<SHEET::Field> &own) -> SHEET::Sheet;

auto shown(const PICTURE::Recipe &recipe) -> Flag;

auto length(const PICTURE::Recipe &recipe, STRING::Hot field, Whole level)
  -> Float;

auto thrown(const PICTURE::Recipe &recipe, Whole level) -> EDGE::Soft;

auto rested(const SHEET::Sheet &sheet, PICTURE::Size size) -> SHEET::Values;

auto scaled(Vector<PICTURE::Rule> effects, Float by) -> Vector<PICTURE::Rule>;

auto put(Vector<PICTURE::Rule> effects, PICTURE::Rule rule)
  -> Vector<PICTURE::Rule>;

auto found(const Vector<PICTURE::Rule> &effects, const String &name)
  -> PICTURE::Rule;

}  // namespace PHOTO::RECIPE::STYLE
