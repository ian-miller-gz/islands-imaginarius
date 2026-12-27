// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "raised.internal.hpp"
#include "raised.menu.hpp"

namespace PHOTO::VIEWS::MENU {

enum Level { FIRST, SECOND, LEVELS };

constexpr STRING::Hot PAGES[] = {"menu", "submenu"};
constexpr STRING::Hot ROWS[] = {"menu.rows", "submenu.rows"};

struct Line {
  String text, key;
  Flag able = true, ticked = false;
  Flag begins = false;
  STRING::Hot id = "";
  void (*act)() = nullptr;
  STRING::Hot leads = "";
  void (*take)(Whole item) = nullptr;
  Whole item = 0;
  Whole rank = 0;
};

struct Standing {
  STRING::Hot name = "";
  Flag filed = false;
  RAISED::Hung hung;
  Vector<Line> lines;
  Flag lit = false;
  Whole cursor = 0;
  Whole row = NONE;
};

auto state(Level level = FIRST) -> Standing &;

auto stands(Level level = FIRST) -> Flag;

void clear(Level level);

void fill(Level level, STRING::Hot name, Vector<Line> lines, Flag filed);

void settle(Level level);

auto lead(Whole row) -> Flag;

void rest();

void still();

void follow(Level level);

void answer(STRING::Hot whose, Whole row);

void mark(Level level, Whole row);

auto lines(STRING::Hot menu) -> Vector<Line>;

auto size(const Vector<Line> &lines) -> GUI::Extent;

void lay(Level level);

auto pressed(Level level) -> Whole;

auto turn(const RAISED::Press &press) -> Flag;

auto box(Level level = FIRST) -> ROOM::Box;

auto over(GUI::Position at) -> STRING::Hot;

}  // namespace PHOTO::VIEWS::MENU
