// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../dress.hpp"

namespace PHOTO::VIEWS::DRESS {

constexpr Float PERIOD = 1.0f;

void open();

void choose(PHOTO::DRESS::Shade shade);

void follow();

namespace GET {

auto state() -> PHOTO::DRESS::State;

auto waiting() -> Flag;

}  // namespace GET

}  // namespace PHOTO::VIEWS::DRESS
