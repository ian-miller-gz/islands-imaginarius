// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../views.hpp"

namespace PHOTO::VIEWS::TILES {

constexpr STRING::Hot NAME = "adjustments";

auto page(Float wide) -> String;

auto deep() -> Float;

void write(GUI::Handle page, Float wide);

}  // namespace PHOTO::VIEWS::TILES
