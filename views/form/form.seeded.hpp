// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <island/gui/gui.hpp>

#include "../../recipe.hpp"

namespace PHOTO::VIEWS::FORM {

void seeded(const RECIPE::Row &row);

auto seeds(GUI::Handle page) -> Flag;

}  // namespace PHOTO::VIEWS::FORM
