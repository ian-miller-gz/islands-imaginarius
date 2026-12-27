// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "split.cross.hpp"

namespace PHOTO::VIEWS::SPLIT {

void asked(void (*told)(Whole region, Whole number));

namespace GET {

auto tab(Whole region, Whole number) -> Cross;

}  // namespace GET

}  // namespace PHOTO::VIEWS::SPLIT
