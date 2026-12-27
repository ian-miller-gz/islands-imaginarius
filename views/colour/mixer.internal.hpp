// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../session.hpp"
#include "../views.colour.hands.hpp"
#include "colour.internal.hpp"

namespace PHOTO::VIEWS::COLOUR::MIXER {

constexpr STRING::Hot PAGE = "mix";

auto boards() -> Part;
auto cells() -> Part;

auto typed(GUI::Handle page, STRING::Hot id) -> Flag;

auto editing(GUI::Handle page) -> String;

void leave(GUI::Handle page);

void note(GUI::Handle page);

void seat(const ROOM::Box &room);

struct Pull {
  Flag stands = false, deaf = false;
  Colour before;
};

auto pull() -> const Pull &;

void read(GUI::Handle page);

auto old(Kind hand) -> Colour;

}  // namespace PHOTO::VIEWS::COLOUR::MIXER
