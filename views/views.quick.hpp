// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include <common.hpp>

namespace PHOTO::VIEWS::QUICK {

constexpr STRING::Hot KEY = "Quick mask";

void turn(Whole document);

namespace GET {

auto standing(Whole document) -> Flag;

}  // namespace GET

}  // namespace PHOTO::VIEWS::QUICK
