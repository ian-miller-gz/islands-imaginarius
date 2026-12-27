// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "../align.hpp"

namespace PHOTO::VIEWS::LAYERS {

void align(Whole document, ALIGN::Edge edge);

void distribute(Whole document, ALIGN::Axis axis);

namespace GET {

auto picked(Whole document) -> Whole;

}  // namespace GET

}  // namespace PHOTO::VIEWS::LAYERS
