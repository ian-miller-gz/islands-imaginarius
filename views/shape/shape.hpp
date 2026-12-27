// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <string_view>

#include "../../tools.hpp"
#include "../../views.hpp"

namespace PHOTO::VIEWS::SHAPE {

constexpr STRING::Hot RECTANGLE = RECIPE::FIGURE::RECTANGLE;
constexpr STRING::Hot ELLIPSE = RECIPE::FIGURE::ELLIPSE;
constexpr STRING::Hot LINE = RECIPE::FIGURE::LINE;
constexpr STRING::Hot POLYGON = RECIPE::FIGURE::POLYGON;

struct Act {
  Whole document = 0, region = 0;
  STRING::Hot tool = "";
  PICTURE::Rule rule;
  Flag centred = false;
  TOOLS::FIGURE::Manner manner;
  Flag pixels = false;
  PATH::Point from, to;
  Flag released = false;
  Flag shown = false;
  TOOLS::FIGURE::Box box;
};

auto act() -> Act &;

auto drop() -> Flag;

auto box(const Act &act) -> TOOLS::FIGURE::Box;

auto pulled(const Act &act) -> Flag;

void guide(const Act &act, const PICTURE::Rule &rule);

auto hand() -> STRING::Hot;

auto sheet(std::string_view tool) -> const SHEET::Sheet &;

auto kept(std::string_view tool) -> SHEET::Values &;

auto got() -> SHEET::Values;
void set(const SHEET::Values &values);

auto current() -> PICTURE::Rule;

void give(const PICTURE::Rule &rule);

auto numbers(PICTURE::Colour colour) -> SHEET::Values;

auto worn(const PICTURE::Recipe &recipe, STRING::Hot field) -> SHEET::Values;

auto part(const SHEET::Values &values, Whole field) -> SHEET::Values;
void lay(SHEET::Values &values, Whole field, const SHEET::Values &part);

auto told(STRING::Hot field) -> Float;

auto rule() -> PICTURE::Rule;

}  // namespace PHOTO::VIEWS::SHAPE
