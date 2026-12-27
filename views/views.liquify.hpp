// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../tools.hpp"

namespace PHOTO::VIEWS::LIQUIFY {

void raise(Whole document);

void settle();

auto apply() -> Flag;

auto cancel() -> Flag;

auto undo() -> Flag;
auto redo() -> Flag;

void pull(VIEWPORT::Point from, VIEWPORT::Point to, Float seconds);

void take(TOOLS::LIQUIFY::Way way);

namespace GET {

auto standing() -> Flag;

auto net() -> const TOOLS::LIQUIFY::Act &;

auto shown() -> const PICTURE::Picture &;

}  // namespace GET

}  // namespace PHOTO::VIEWS::LIQUIFY
