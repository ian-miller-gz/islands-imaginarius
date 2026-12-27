// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma GCC optimize("O2")
#include <algorithm>

#include "tools.quick.internal.hpp"

namespace {
using namespace PHOTO;
using PICTURE::Colour;

void evened(Vector<Colour> &colours, Whole step) {
  constexpr PICTURE::Channel Colour::*PARTS[] = {
    &Colour::red, &Colour::green, &Colour::blue};
  const Vector<Colour> before = colours;
  const auto clear = [&](Whole at) { return before[at].alpha < 128; };
  for (Whole at = step; at + step < colours.size(); ++at) {
    if (clear(at) || clear(at - step) || clear(at + step)) continue;
    for (const auto part : PARTS)
      colours[at].*part = PICTURE::Channel(
        (before[at - step].*part + before[at].*part + before[at + step].*part) /
        3);
  }
}

}  // namespace

void PHOTO::TOOLS::QUICK::calm(Field &field) {
  field.calm = field.colours;
  ::evened(field.calm, 1);
  ::evened(field.calm, field.wide);
}
