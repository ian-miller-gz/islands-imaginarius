// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../cartridge.hpp"
#include "../views.face.hpp"
#include "raised.hpp"

namespace PHOTO::VIEWS::RAISED {

enum Level { UNDER, OVER, LEVELS };

constexpr STRING::Hot PLATE = "raised", CLOSE = "raised.close";
constexpr STRING::Hot PLATES[] = {"raised.held", PLATE};

struct Raiser {
  String page, id;
  Control control;
};

struct Hung {
  Raiser at;
  Seat seat = BESIDE;
  ROOM::Box box;
  Whole born = 0;
  Float north = 0;
};

struct Press {
  Flag stands = false;
  GUI::Position at;
};

struct Standing {
  STRING::Hot name = "";
  Hung hung;
  Flag pulled = false;
  Flag leaves = false;
  String title;
};

auto state(Level level) -> Standing &;

auto top() -> Level;

auto find(std::string_view name) -> const Window *;

auto window(Level level) -> const Window *;

auto window() -> const Window *;

auto leave(Level level, Leaving how) -> Flag;

auto leave(Leaving how) -> Flag;

void settle();

void pull(Level level);

auto page(Level level) -> GUI::Handle;

void drive(const Press &press);

void hang(Hung &hung, const Control &at, Seat seat);

void hang(Hung &hung, Float wide, Float deep);

auto outside(const Hung &hung, const Press &press) -> Flag;

auto box(const Control &control) -> ROOM::Box;

auto holds(const ROOM::Box &box, GUI::Position at) -> Flag;

auto room() -> ROOM::Box;

void close();

void press(GUI::Handle page, STRING::Hot button);

}  // namespace PHOTO::VIEWS::RAISED
