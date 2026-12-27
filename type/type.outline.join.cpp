// SPDX-License-Identifier: AGPL-3.0-or-later
#include "type.internal.hpp"

void PHOTO::FONTS::join(PATH::Path &path) {
  if (path.lines.empty()) return;
  Vector<PATH::Knot> &knots = path.lines.back().knots;
  if (knots.size() > 1 && knots.front().at == knots.back().at) {
    knots.front().in = knots.back().in;
    knots.pop_back();
  }
  for (PATH::Knot &knot : knots) knot.smooth = PATH::aligned(knot);
}
