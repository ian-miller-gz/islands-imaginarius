// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../cartridge.hpp"
#include "../../views.hpp"

namespace PHOTO::VIEWS::BAR {

constexpr STRING::Hot PAGE = "photo";

auto raised() -> Whole;

auto shown(const Word &word) -> Flag;

void step(Flag east);

}  // namespace PHOTO::VIEWS::BAR
