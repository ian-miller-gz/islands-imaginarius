// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "picture.hpp"

namespace PHOTO::PICTURE::BEYOND {

auto window(const Layer &layer) -> Window;

auto joined(const Window &one, const Window &other) -> Window;

auto room(const Window &wanted, Size size) -> Window;

auto wide(const Layer &layer, const Window &window, Flag edged = false)
  -> Layer;

auto shade(const Cover &known, Cell from, Whole across, Whole tile, Flag edged)
  -> Shade;

auto narrow(Layer wide, const Window &window, Size size) -> Layer;

auto cut(Layer layer, const Window &window) -> Layer;

auto framed(const Layer &layer, Cell by, Size size, const Window &window)
  -> Layer;

auto drawn(const Layer &layer) -> Window;

}  // namespace PHOTO::PICTURE::BEYOND
