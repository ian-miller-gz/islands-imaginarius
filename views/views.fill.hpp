// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../sheet.hpp"
#include "../tools.hpp"

namespace PHOTO::VIEWS::FILL {

constexpr STRING::Hot NAME = "bucket";
constexpr STRING::Hot WINDOW = "fill";

struct Way {
  PICTURE::Blend blend = PICTURE::NORMAL;
  Whole opacity = 100;
};

struct Choice {
  TOOLS::FILL::Choice where{.tolerance = 32};
  Way way;
};

void choose(const Choice &choice);

void press(Whole document, PICTURE::Cell at, const Choice &choice);

struct All {
  PICTURE::Colour colour;
  Way way;
  Flag keep = false;
};

void lay(Whole document, const All &all);

void raise();

auto withdraw() -> Flag;

struct Told {
  Whole laid = 0;
  Whole frames = 0;
  Float seconds = 0.0f;
};

auto options() -> const SHEET::Sheet &;
void set(const SHEET::Values &values);

namespace GET {

auto choice() -> const Choice &;

auto values() -> SHEET::Values;

auto working(Whole document) -> Flag;

auto told() -> const Told &;

}  // namespace GET

}  // namespace PHOTO::VIEWS::FILL
