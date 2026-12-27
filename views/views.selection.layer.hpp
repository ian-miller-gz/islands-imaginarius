// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.selection.hpp"

namespace PHOTO::VIEWS::SELECTION {

enum From { PIXELS, MASK };

void load(Whole document, Whole layer, From from, Join join);

}  // namespace PHOTO::VIEWS::SELECTION
