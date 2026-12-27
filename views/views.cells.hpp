// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>
#include <island/gui/gui.hpp>

#include "../palette.hpp"

namespace PHOTO::VIEWS::CELLS {

auto ticked(GUI::Handle page, STRING::Hot id, Flag standing) -> Flag;

void tick(GUI::Handle page, STRING::Hot id, Flag on);

void dim(GUI::Handle page, STRING::Hot id, Flag idle);

auto coloured(PHOTO::PALETTE::Colour colour) -> GFX::Color;

}  // namespace PHOTO::VIEWS::CELLS
