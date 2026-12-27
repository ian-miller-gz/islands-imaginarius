// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../views.hpp"
#include "options.page.hpp"

namespace PHOTO::VIEWS::OPTIONS {

constexpr STRING::Hot PLATE = "options.plate";

auto placed() -> GFX::Viewport;

auto headed(const ROSTER::Tool &tool) -> Head;

auto tips() -> Flag;

auto fitted(const SHEET::Sheet &sheet, Float room) -> SHEET::Frame;

void press(GUI::Handle page);

}  // namespace PHOTO::VIEWS::OPTIONS
