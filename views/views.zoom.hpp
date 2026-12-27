// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../sheet.hpp"

namespace PHOTO::VIEWS::ZOOM {

auto step(Integer turns) -> Flag;

auto to(Float scale) -> Flag;

auto fit() -> Flag;

auto fill() -> Flag;

auto hand() -> const SHEET::Sheet &;
void press(Whole place);

namespace GET {

auto able() -> Flag;

auto spaced() -> Flag;

}  // namespace GET

}  // namespace PHOTO::VIEWS::ZOOM
