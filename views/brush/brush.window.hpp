// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../views.values.hpp"
#include "brush.hpp"
#include "brush.tips.hpp"

namespace PHOTO::VIEWS::BRUSH {

constexpr STRING::Hot WINDOW = "nib", PANEL = "window.nib";
constexpr Float CELL = 36.0f, ROW = 44.0f, MARK = 28.0f;
constexpr Whole ACROSS = 6;

auto sheet(Flag hard) -> const SHEET::Sheet &;

auto page(Flag hard) -> String;

auto button(Whole ready) -> STRING::Hot;

void raise(const RAISED::Control &at);

}  // namespace PHOTO::VIEWS::BRUSH
