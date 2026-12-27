// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.room.hpp"

namespace PHOTO::VIEWS::DOCK {

enum Group { COLOUR, PROPERTIES, LAYERS, GROUPS };

struct Panel {
  STRING::Hot name = "";
  STRING::Hot page = "";
  STRING::Hot title = "";
  Group group = LAYERS;
  Whole rank = 0;
  auto (*wanted)() -> Float = nullptr;
  void (*turn)(const ROOM::Box &room) = nullptr;
  STRING::Hot body = "";
  STRING::Hot key = "";
};

auto offer(const Panel &panel) -> Flag;

void show(STRING::Hot name);

auto toggle(STRING::Hot name) -> Flag;

void fold(Whole group, Flag folded);

void reset();

namespace GET {

auto shown(STRING::Hot name) -> Flag;

auto room(STRING::Hot name) -> ROOM::Box;

auto seat(STRING::Hot page) -> GFX::Viewport;

}  // namespace GET

}  // namespace PHOTO::VIEWS::DOCK
