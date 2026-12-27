// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../tools.hpp"

namespace PHOTO::VIEWS::TRANSFORM {

void raise(Whole document, TOOLS::HANDLES::Mode mode = TOOLS::HANDLES::FREE);

void once(Whole document, const PICTURE::Matrix &about, const String &act);

void settle();

auto apply() -> Flag;
auto cancel() -> Flag;

namespace GET {

auto standing(Whole document) -> Flag;

auto box() -> TOOLS::HANDLES::Box;

auto even() -> Flag;

}  // namespace GET

}  // namespace PHOTO::VIEWS::TRANSFORM
