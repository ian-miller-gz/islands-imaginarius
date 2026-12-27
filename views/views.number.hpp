// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once

#include <common.hpp>
#include <island/gui/gui.hpp>

namespace PHOTO::VIEWS::NUMBER {

struct Cell {
  STRING::Hot id = "";
  Integer value = 0, least = 0, most = 1;
};

auto given(GUI::Handle page, STRING::Hot id, Integer standing) -> Integer;
auto walked(GUI::Handle page, STRING::Hot id, Integer standing, Flag ended)
  -> String;
auto entered(GUI::Handle page) -> Flag;
void write(GUI::Handle page, const Cell &cell);
void type(GUI::Handle page, STRING::Hot id, Integer value);
auto reached(Whole side, Whole standing) -> Whole;

}  // namespace PHOTO::VIEWS::NUMBER
