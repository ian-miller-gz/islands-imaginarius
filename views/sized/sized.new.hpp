// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../session.hpp"
#include "../../views.hpp"

namespace PHOTO::VIEWS::SIZED::MADE {

using SESSION::BLANK::Blank;

auto wanted() -> Blank &;

void begin(GUI::Handle page);

auto end(RAISED::Leaving how) -> Flag;

auto name(GUI::Handle page) -> Flag;

void presets(GUI::Handle page);

void grounds(GUI::Handle page);

void create();

}  // namespace PHOTO::VIEWS::SIZED::MADE
