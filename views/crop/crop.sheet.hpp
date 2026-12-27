// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "crop.hpp"

namespace PHOTO::VIEWS::CROP {

enum Field { RATIO, SWAP, WIDTH, HEIGHT, ANGLE, LINES, CANCEL, APPLY };

auto sheet() -> SHEET::Sheet &;
auto got() -> SHEET::Values;
void set(const SHEET::Values &values);
void press(Whole field);

}  // namespace PHOTO::VIEWS::CROP
