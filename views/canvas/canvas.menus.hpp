// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../views.hpp"

namespace PHOTO::VIEWS::CANVAS::MENUS {

constexpr STRING::Hot LAYERS = "canvas.layers";

auto wanted() -> STRING::Hot;

void raise(const PRESS::Pull &pull, const RAISED::Control &at);

void list(const PRESS::Pull &pull, const RAISED::Control &at);

void turn();

}  // namespace PHOTO::VIEWS::CANVAS::MENUS
