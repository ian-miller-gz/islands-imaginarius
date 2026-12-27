// SPDX-License-Identifier: AGPL-3.0-or-later
#pragma once
#include "path.stroke.hpp"

namespace PHOTO::PATH {

struct Nib {
  double half = 0;
  Join join = MITRE;
  Cap cap = BUTT;
  double step = 0;
};

void put(Flat &flat, Vector<Point> points);

void join(
  Flat &flat, const Nib &nib, Point at, Point before, Point after, Flag knot);

void cap(Flat &flat, const Nib &nib, Point at, Point way);

}  // namespace PHOTO::PATH
