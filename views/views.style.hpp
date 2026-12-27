// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../picture.hpp"
#include "raised/raised.hpp"

namespace PHOTO::VIEWS::STYLE {

constexpr STRING::Hot MENU = "layer.style";

void raise(const String &effect, const RAISED::Control &at);

void copy();

void paste();

void clear();

namespace GET {

auto able(const PICTURE::Layer &layer) -> Flag;

auto copied() -> Flag;

}  // namespace GET

}  // namespace PHOTO::VIEWS::STYLE
