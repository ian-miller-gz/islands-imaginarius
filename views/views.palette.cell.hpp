// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PHOTO::VIEWS::PALETTE {

constexpr STRING::Hot PAGE = "swatches", LIST = "swatches.rows";
constexpr STRING::Hot CELL = ".cell.";

namespace GET {

auto cell(Whole swatch) -> const String &;

}  // namespace GET

}  // namespace PHOTO::VIEWS::PALETTE
