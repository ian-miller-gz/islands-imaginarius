// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "stroke.hpp"

namespace PHOTO::VIEWS::STROKE {

auto ends() -> Map<Whole, VIEWPORT::Point> &;

void walk(Act &now);

}  // namespace PHOTO::VIEWS::STROKE
