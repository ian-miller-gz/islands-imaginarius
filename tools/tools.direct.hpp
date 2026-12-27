// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "tools.pen.hpp"

namespace PHOTO::TOOLS::DIRECT {

using PEN::Hand, PEN::Point, PEN::Seat;

auto pressed(Hand &hand, Point at, double within, Flag more) -> Flag;

auto moved(const Hand &start, Point by, Flag alone) -> PATH::Path;

auto removed(const Hand &hand) -> PATH::Path;

void framed(Hand &hand, Point from, Point to, Flag more);

void all(Hand &hand);

}  // namespace PHOTO::TOOLS::DIRECT
