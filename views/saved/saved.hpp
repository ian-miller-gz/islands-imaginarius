// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../tools.hpp"

namespace PHOTO::VIEWS::SAVED {

void save(Whole document, const String &name = "");

void load(Whole document, Whole place, TOOLS::SELECT::Join join);

void remove(Whole document, Whole place);

void rename(Whole document, Whole place, const String &name);

}  // namespace PHOTO::VIEWS::SAVED
