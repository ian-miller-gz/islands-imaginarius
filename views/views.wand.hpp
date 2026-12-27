// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../sheet.hpp"
#include "views.selection.hpp"

namespace PHOTO::VIEWS::WAND {

constexpr STRING::Hot NAME = "wand";
using Choice = TOOLS::WAND::Choice;

void choose(const Choice &choice);

void press(Whole document, PICTURE::Cell at, SELECTION::Join join);

void like(Whole document, TOOLS::WAND::Way way);

auto options() -> const SHEET::Sheet &;
void set(const SHEET::Values &values);

auto withdraw(Whole document) -> Flag;

struct Told {
  Whole frames = 0;
  Float seconds = 0.0f;
};

namespace GET {

auto choice() -> const Choice &;

auto values() -> SHEET::Values;

auto working(Whole document) -> Flag;

auto told() -> const Told &;

}  // namespace GET

}  // namespace PHOTO::VIEWS::WAND
