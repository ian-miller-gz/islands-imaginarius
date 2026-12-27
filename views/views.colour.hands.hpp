// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "views.colour.hpp"

namespace PHOTO::VIEWS::COLOUR {

void mix(Kind hand, const Mix &mix);

void give(Kind hand, Colour colour);

void follow();

namespace GET {

auto held(Kind hand) -> Colour;

auto mix(Kind hand) -> Mix;

}  // namespace GET

}  // namespace PHOTO::VIEWS::COLOUR
