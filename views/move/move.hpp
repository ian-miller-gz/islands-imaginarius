// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../tools.hpp"
#include "../../views.hpp"

namespace PHOTO::VIEWS::MOVE {

constexpr STRING::Hot NAME = "move";
constexpr STRING::Hot AREA = "Select";

enum Whom { LAYER, GROUP };

struct Choice {
  Flag automatic = false;
  Whom whom = LAYER;
  Flag boxed = false;
};

auto choice() -> Choice &;

auto options() -> const SHEET::Sheet &;
auto values() -> SHEET::Values;
void set(const SHEET::Values &values);

void press(Whole field);

auto handed() -> Flag;

void pick(Whole document, PICTURE::Cell at);

auto nudge(PICTURE::Cell by) -> Flag;

void settle();

auto walled(Whole document, PICTURE::Cell by) -> PICTURE::Cell;

auto act(STRING::Hot moved) -> String;

}  // namespace PHOTO::VIEWS::MOVE
