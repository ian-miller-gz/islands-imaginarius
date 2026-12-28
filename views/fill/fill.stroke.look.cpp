// SPDX-License-Identifier: AGPL-3.0-or-later
#include <cmath>

#include "fill.stroke.hpp"

using namespace PHOTO;

auto PHOTO::VIEWS::FILL::EDGE::look(const SHEET::Values &values) -> Look {
  enum Place { WIDTH, RED, GREEN, BLUE, ALPHA, SIDE, MODE, OPACITY };
  const auto byte = [&values](Whole at) {
    return PICTURE::Channel(std::llround(values[at]));
  };
  return {
    .width = values[WIDTH],
    .side = TOOLS::EDGING::Side(values[SIDE]),
    .colour = {byte(RED), byte(GREEN), byte(BLUE), byte(ALPHA)},
    .blend = PICTURE::Blend(values[MODE]),
    .opacity = PICTURE::STACK::kept(Whole(values[OPACITY]))};
}
