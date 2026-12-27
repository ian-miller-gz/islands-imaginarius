// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../../views.hpp"

namespace PHOTO::VIEWS::ZOOM {

auto sheet() -> const SHEET::Sheet &;
auto got() -> SHEET::Values;
void set(const SHEET::Values &values);

}  // namespace PHOTO::VIEWS::ZOOM
